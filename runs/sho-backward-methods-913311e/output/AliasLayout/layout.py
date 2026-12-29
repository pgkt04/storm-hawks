"""Cold W38/W39 owner, partition, source-coordinate and label projection. No guest code loading."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import struct
import sys

S = '8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26'
C = '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'
I = '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5'
F = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
PE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
REFS = '5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'
W1B = 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'
W1S = 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627'
# (registered entry, lower destination). Identity/root/slot come independently from pinned W1.
PAIRS = {0x41fe40:0x41fd70, 0x43d430:0x43d3b0, 0x44ff10:0x44fe20,
         0x652000:0x651fb0, 0x6521a0:0x652150, 0x815110:0x8150c0}
# Two independent W40 interior-word holds, corroborated below from the inert PE.
WORDS = {0x43d430:((0x994348,0x43d3c9),(0x99434c,0x43d3f9),(0x994350,0x43d429)),
         0x44ff10:((0x9956a8,0x44fe40),(0x9956ac,0x44fe6b))}
AH = 'entry name registration slot destination ranges'.split()
FH = 'entry_va name thunk name_source body_byte_count inclusive_ranges'.split()
GH = FH + 'instructions ops stops'.split()
LH = 'source line scope name role target witness'.split()
SH = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
LB = re.compile(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((?:fn|part|orphan)_[0-9a-f]{8})\},$', re.M)
EDGE = re.compile(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(,FrameAction::[^\r\n}]+)?\},$', re.M)
CASE = re.compile(rb'^case (0x[0-9a-f]+):\n// guest \1 size=([0-9]+) ops=([0-9]+) kind=([a-z]+)\n', re.M)
DEF = re.compile(rb'^Transfer ((?:fn|part|orphan)_[0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n', re.M)

def need(ok, msg):
    if not ok:
        raise ValueError(msg)

def digest(raw):
    return sha256(raw).hexdigest()

def pinned(path, pin):
    b = path.read_bytes()
    need(digest(b) == pin, f'{path}: digest differs')
    return b

def unambiguous_json(raw):
    def object_record(pairs):
        result=dict(pairs)
        need(len(result)==len(pairs), 'duplicate JSON key')
        return result
    return json.loads(raw,object_pairs_hook=object_record)

def table(raw, hdr=None):
    need(raw.endswith(b'\n') and b'\r' not in raw and b'\0' not in raw, 'TSV framing')
    rows = [s.split('\t') for s in raw[:-1].decode('ascii').split('\n')]
    fields = rows.pop(0)
    need(len(set(fields)) == len(fields) and (hdr is None or fields == hdr), 'TSV header')
    need(all(len(r) == len(fields) for r in rows), 'TSV width')
    return fields, rows

def dicts(raw, hdr=None):
    fields, rows = table(raw, hdr)
    return [dict(zip(fields, row)) for row in rows]

def pack(fields, rows):
    return ''.join('\t'.join(map(str, r)) + '\n' for r in [fields, *rows]).encode('ascii')

def hexint(x):
    return int(x, 16)

def pe_sections(raw):
    n = struct.unpack_from('<I', raw, 0x3c)[0]
    need(raw[n:n+4] == b'PE\0\0', 'PE signature')
    _, count, _, _, _, opt, _ = struct.unpack_from('<HHIIIHH', raw, n+4)
    base = struct.unpack_from('<I', raw, n+24+28)[0]
    sections = {}
    for j in range(count):
        p = n + 24 + opt + j*40
        name, vs, va, size, off = struct.unpack_from('<8sIIII', raw, p)
        sections[name.rstrip(b'\x00')] = (base+va, base+va+vs, size, off)
    return sections

def audit_holds(raw, sec):
    lo, hi, size, off = sec[b'.rdata']
    for e, words in WORDS.items():
        for a,t in words:
            need(lo <= a <= min(hi, lo+size)-4 and struct.unpack_from('<I', raw, off+a-lo)[0] == t
                 and PAIRS[e] < t < e, 'no independent interior-word witness')

def candidate_body(entry, rows):
    """Follow only cold site-shape topology inside the named envelope. A CALL resume is lexical, not proof of return."""
    work, seen = [entry], set()
    while work:
        a = work.pop()
        if a in seen: continue
        need(a in rows, f'{a:#x}: successor not an instruction start')
        seen.add(a)
        size, _, form, kind, target, why = rows[a]
        if form == 'RET': need(kind == 'ret', 'unmatched RET'); continue
        if form == 'CALL':
            need(kind == 'stop' and why in ('call-unowned-resume','not-near-direct-call'), 'unclassified CALL')
        elif kind == 'branch':
            need(target is not None and form.startswith('J'), 'unclassified branch')
            work.append(target)
            if form == 'JMP': continue
        else: need(kind == 'native', 'unclassified nontransfer')
        work.append(a+size)
    need(seen == set(rows), f'{entry:#x}: disconnected or clipped')
    spans = []
    for a in sorted(seen):
        end = a+rows[a][0]
        if spans and spans[-1][1] == a: spans[-1][1] = end
        else: spans.append([a,end])
    return spans

def fmt_spans(spans):
    return ';'.join(f'{a:08x}-{b-1:08x}' for a,b in spans)

def selected(raw, pool, holds):
    _, rows = table(raw, AH)
    last = -1
    out = set()
    for r in rows:
        e = int(r[0], 16)
        need(e > last and e not in holds and pool.get(e) == r, f'noncanonical, held or inexact approval {r[0]}')
        out.add(e); last=e
    return out

def owner_table(raw, hdr):
    _, rows = table(raw, hdr)
    out = {hexint(r[0]):r for r in rows}
    need(len(out) == len(rows) and list(out) == sorted(out), 'unsorted/duplicate owners')
    return out

def intervals(rows):
    result = []
    for e,r in rows.items():
        fragments=r[5].split(';')
        need(all(re.fullmatch(r'[0-9a-f]{8}-[0-9a-f]{8}',t) for t in fragments),'noncanonical owner range')
        spans = [(int(t[:8],16),int(t[9:],16)+1) for t in fragments]
        need(all(l<h for l,h in spans) and spans==sorted(spans),'invalid owner range')
        need(any(l <= e < h for l,h in spans) and sum(h-l for l,h in spans)==int(r[4]), 'owner entry or size')
        result.extend((l,h,e) for l,h in spans)
    result.sort()
    need(all(left[1] <= right[0] for left,right in zip(result,result[1:])), 'owner ranges overlap')
    return result

def location(target, spans, starts):
    i = bisect_right(starts, target)-1
    return spans[i] if i>=0 and target<spans[i][1] else None

def sym(a, owner):
    return f"{'fn' if owner == a else 'part' if owner else 'orphan'}_{a:08x}"

def extract_program(data):
    b = data.split(b'static constinit const Block blocks[] = {\n'); need(len(b)==2,'block array')
    body, sep, rest = b[1].partition(b'\n};\n'); need(sep, 'unterminated block array')
    blocks = [(int(a,16),int(z,16),int(o,16),s.decode()) for a,z,o,s in LB.findall(body)]
    need(len(blocks)==1+body.count(b'\n') and all(s==sym(a,o) for a,z,o,s in blocks),'block identity')
    hdr = re.match(rb'static constinit const std::array<CallEdge,([0-9]+)> edges\{\{\n',rest); need(hdr, 'edge array')
    body, sep, tail = rest[hdr.end():].partition(b'\n}};\n'); need(sep,'unterminated edge array')
    edges = [(int(a,16),int(t,16),int(r,16),spec.decode()) for a,t,r,spec in EDGE.findall(body)]
    need(len(edges)==int(hdr[1])==1+body.count(b'\n') and sorted({x[0] for x in edges}) == [x[0] for x in edges], 'edge index')
    return blocks,edges

def block_project(old, bodies, subset):
    out=[]; shifts=defaultdict(list); starts=[r[0] for r in old]; touched={}; counts=Counter()
    for e in subset:
        for pc,r in bodies[e].items():
            part=location(pc,old,starts)
            need(part and pc+r[0]<=part[1] and not part[2], 'new site crosses or displaces an old block')
            lo=part[0]; need(touched.setdefault(lo,e)==e,'conflicting proposed owners')
            counts[lo]+=r[0]
    for a,z,o,s in old:
        e=touched.get(a)
        if e is None:
            out.append((a,z,o,s)); continue
        need(counts[a]==z-a and a in bodies[e], 'partial old block')
        n=a; shifts[a>>16].append((a,1))  # new owner comment in old block
        if a < e < z:
            prev=next(p for p,r in bodies[e].items() if p+r[0]==e)
            terminated=bodies[e][prev][3] not in ('native','service','data','bind','invoke')
            out.append((a,e,e,sym(a,e))); n=e
            shifts[e>>16].append((e,6+int(not terminated)))  # old close, default and braces, new owned switch
        out.append((n,z,e,sym(n,e)))
    return out,shifts

def census_sites(raw, label_targets, owners):
    need(raw.startswith(SH), 'site header')
    bodies = {e:{} for e in PAIRS}; requested={}; edges=[]; blocks=[]; old_end=0; old_owner=None; length=0; band=None
    # The sparse method envelope predicate is only an IO filter; each source record is still used for full partition and ingress.
    targets={f'{t:#x}'.encode() for t in label_targets}; windows={f'{a:#x}'.encode():e for e,d in PAIRS.items() for a in range(d,e+9)}
    iv=intervals(owners); i=0; totals=defaultdict(lambda:[0,0,0,0]); holes=[]
    stream=io.BytesIO(raw);stream.readline()
    for line in stream:
        va,sz,ops,own,form,kind,target,why = line[:-1].split(b'\t'); a=int(va,16); n=int(sz); o=int(own,16) if own else 0
        need(a>=old_end and n>0,'unordered or overlapping sites')
        if a!=old_end and old_owner is not None:holes.append((old_end,a))
        while i<len(iv) and iv[i][1]<=a:i+=1
        if i<len(iv) and iv[i][0]<a+n:
            l,h,expected=iv[i];need(l<=a<a+n<=h and o==expected,'site crosses W22 extent')
        else:need(not o,'site has no W22 owner')
        values=totals[o];values[0]+=1;values[1]+=int(ops);values[2]+=int(kind==b'stop');values[3]+=n
        if old_end!=a or o!=old_owner or o==a or length==512 or band!=a>>16:
            if blocks: blocks[-1][1]=old_end
            blocks.append([a,None,o,sym(a,o)]); length=0
        old_owner=o; old_end=a+n; length+=1; band=a>>16
        if va in targets: requested[a]=(n,int(ops),o,kind.decode())
        if va in windows:
            e=windows[va]; need(not own and a+n<=e+9, 'candidate site owned/straddles endpoint')
            bodies[e][a]=(n,int(ops),form.decode(),kind.decode(),int(target,16) if target else None,why.decode())
        if target in windows:
            need(va in windows and windows[target]==windows[va] and kind==b'branch', 'foreign control ingress')
        if kind in (b'call',b'initializer'): edges.append((a,int(target,16),a+n))
    blocks[-1][1]=old_end
    return bodies,requested,list(map(tuple,blocks)),edges,totals,holes

def project_site_digest(raw, bodies, subset):
    """Replace selected rows in a byte stream by splice; hash every unaffected byte unchanged."""
    h=sha256(); at=0; mv=memoryview(raw)
    for e in sorted(subset):
        for a,(size,n,form,kind,t,why) in bodies[e].items():
            pos=raw.index(f'\n{a:#x}\t'.encode(),max(0,at-1))+1
            end=raw.index(b'\n',pos)+1; h.update(mv[at:pos]); at=end
            if why=='call-unowned-resume': kind,why='call',''
            h.update(f'{a:#x}\t{size}\t{n}\t{e:#x}\t{form}\t{kind}\t{hex(t) if t is not None else ""}\t{why}\n'.encode())
    h.update(mv[at:]);return h.hexdigest()

def splice_digest(data, edits):
    h=sha256(); at=0; mv=memoryview(data)
    for lo,hi,replacement in sorted(edits,key=lambda item:item[0]):
        need(at<=lo<=hi<=len(data), 'overlapping source changes')
        h.update(mv[at:lo]);h.update(replacement);at=hi
    h.update(mv[at:]);return h.hexdigest()

def patch_field(data, edits, needle, replacement):
    need(data.count(needle)==1, 'missing or ambiguous structural source token')
    pos=data.index(needle);edits.append((pos,pos+len(needle),replacement))

def source_seals(base, files, bodies, subset, blocks, pb, oldedges, addededges):
    """Only opaque byte slicing: untouched instructions, declarations, frame specs and arms keep their original bytes."""
    names={}; updates=defaultdict(dict); revised=defaultdict(dict)
    need(len(blocks)==len(pb), 'not a stationary eligible partition')
    for (a,z,o,s),(n,end,e,q) in zip(blocks,pb):
        need((a,z)==(n,end),'moving dispatch boundary')
        if s==q:continue
        need(e in subset and not o and q==sym(n,e),'disallowed symbol change')
        names[s]=(a,z,e,q);revised[a>>16][s]=(e,q)
    for e in subset:
        for pc,rs in bodies[e].items():updates[pc>>16][pc]=(e,rs)
    seals={f:h for f,h in files.items() if f.startswith('bands/')}
    for band in updates:
        key=f'bands/{band<<16:08x}.cpp';raw=pinned(base/key,files[key]); edits=[]; affected=updates[band]; matched=set(); seen_headers=set()
        for m in DEF.finditer(raw):
            old=m[1].decode()
            if old not in revised[band]:continue
            e,new=revised[band][old]; seen_headers.add(old)
            edits.extend([(m.start(),m.start(),f'// FUN_{e:08x} (entry {e:#x})\n'.encode()),(m.start(1),m.end(1),new.encode())])
        need(seen_headers==revised[band].keys(),'missing baseline source symbol')
        for m in CASE.finditer(raw):
            pc=int(m[1],16)
            if pc not in affected:continue
            need(pc not in matched,'duplicate case in source'); matched.add(pc)
            e,(n,ops,form,kind,t,why)=affected[pc];need((m[2],m[3],m[4])==(str(n).encode(),str(ops).encode(),kind.encode()),'case marker different')
            i=m.end();j=raw.index(b'\n',i)
            if why=='call-unowned-resume':
                need(form=='CALL' and raw.startswith(f'return stop({pc:#x},"CALL","call-unowned-resume"); // '.encode(),i),'old call refusal statement')
                edits.extend([(m.start(4),m.end(4),b'call'),(i,j,f'return call(m,{e:#x},{pc:#x},{t:#x},{pc+n:#x});'.encode())])
            elif kind=='branch':
                need(t in bodies[e] and raw.startswith(f'return branch(0x0,{t:#x},{pc+n:#x},'.encode(),i),'branch source/target/resume')
                j=i+len(b'return branch('); edits.append((j,j+3,hex(e).encode()))
        need(matched==affected.keys(), 'body case absent'); seals[key]=splice_digest(raw,edits)
    prog=pinned(base/'program.cpp',files['program.cpp']);syms=pinned(base/'link_symbols.txt',files['link_symbols.txt']); mods=[]; smods=[]
    need(syms.startswith(b''.join(s.encode()+b'\n' for a,z,o,s in blocks)), 'old symbol prefix differs')
    for s,(a,z,e,q) in names.items():
        for old,new in [(f'\nTransfer {s}(Client&,u32);\n',f'\nTransfer {q}(Client&,u32);\n'),(f'\n{{{a:#x},{z:#x},0x0,&{s}}},\n',f'\n{{{a:#x},{z:#x},{e:#x},&{q}}},\n')]:
            # Match full row for validation but don't put its boundary LF in the replacement interval.
            token=old.encode();need(prog.count(token)==1,'cold declaration/dispatch row');lo=prog.index(token)+1;mods.append((lo,lo+len(token)-2,new[1:-1].encode()))
        token=s.encode()+b'\n'; need(syms.count(token)==1,'old symbol uniqueness');lo=syms.index(token);smods.append((lo,lo+len(token)-1,q.encode()))
    if addededges:
        before=f'static constinit const std::array<CallEdge,{len(oldedges)}> edges{{{{\n'.encode();after=f'static constinit const std::array<CallEdge,{len(oldedges)+len(addededges)}> edges{{{{\n'.encode();patch_field(prog,mods,before,after)
        incoming=defaultdict(list);targets=[r[0] for r in oldedges]; records=list(EDGE.finditer(prog));need(len(records)==len(oldedges),'cold call record count')
        for pc,t,r,spec in sorted(addededges):
            i=bisect_right(targets,pc);need((not i or targets[i-1]!=pc) and not spec, 'edge collides with old or gains frame');offset=records[i].start() if i<len(records) else records[-1].end()+1
            incoming[offset].append(f'{{{pc:#x},{t:#x},{r:#x}}},\n'.encode())
        mods.extend((off,off,b''.join(rows)) for off,rows in incoming.items())
    seals['program.cpp']=splice_digest(prog,mods);seals['link_symbols.txt']=splice_digest(syms,smods);return seals

def band_links(base, files, pc_info, blocks):
    out={}; starts=[b[0] for b in blocks]; wanted=defaultdict(set)
    for pc in pc_info:wanted[pc>>16].add(pc)
    for band, pcs in wanted.items():
        key=f'bands/{band<<16:08x}.cpp'; raw=pinned(base/key,files[key]); defs=[(m.start(),m[1].decode()) for m in DEF.finditer(raw)]
        need([s for _,s in defs]==[s for a,z,o,s in blocks if a>>16==band],f'{key}: definition order')
        offsets=[p for p,_ in defs]; at=0; line=1
        for m in CASE.finditer(raw):
            pc=int(m[1],16)
            if pc not in pcs:continue
            n,ops,o,k=pc_info[pc]; b=location(pc,blocks,starts)
            i=bisect_right(offsets,m.start())-1
            need(b and b[2]==o and i>=0 and defs[i][1]==b[3] and tuple(m.groups()[1:])==(str(n).encode(),str(ops).encode(),k.encode()) and pc not in out, f'{pc:#x}: wrong physical case')
            line+=raw.count(b'\n',at,m.start()); at=m.start();out[pc]=(b[3],key,line)
    need(out.keys()==pc_info.keys(),'missing physical cases');return out

def label_join(labels, links, projected, blocks, pblocks, funcs, pfuncs, gaps, sec):
    bs=[b[0] for b in blocks];ps=[b[0] for b in pblocks]; gs=[g[0] for g in gaps]
    f=intervals(funcs); fs=[s[0] for s in f]; p=intervals(pfuncs); pfs=[s[0] for s in p]
    result={}
    for row in labels:
        a=int(row['target'],16); key=(a, row['role']=='type')
        if key in result:continue
        if a in links:
            need(not key[1], 'type collides with code'); aa=[]
            for lbs,lows,ints,istarts,owners,physical in [(blocks,bs,f,fs,funcs,links),(pblocks,ps,p,pfs,pfuncs,projected)]:
                found=location(a,lbs,lows); ir=location(a,ints,istarts); own=ir[2] if ir else 0
                need(found and own==found[2] and found[3]==physical[a][0],f'{a:#x}: owner/physical mismatch')
                st='unowned' if not own else ('thunk' if a==own and owners[a][2]=='1' else 'entry' if a==own else 'interior')
                aa += [st,hex(own) if own else '',*physical[a]]
        else:
            need(not location(a,blocks,bs) and not location(a,pblocks,ps),f'{a:#x}: expected exact case not offcut')
            if key[1]: need(sec[b'.data'][0]<=a<sec[b'.data'][1], 'type target not .data'); st='data'
            else: need(location(a,gaps,gs),f'{a:#x}: missing explicit gap'); st='gap'
            aa=[st,'','','','']*2
        result[key]=aa
    return result

def compare(value, expected, name):
    need(value==expected, name+' differs')

def run(a):
    root=a.root.resolve(); base=root/a.baseline
    need((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha)==(S,C,I),'wrong W38 controls')
    trio=(bool(a.post),bool(a.owners),bool(a.owners_sha));need(all(trio) or not any(trio),'post/owners/owners-sha are inseparable')
    approval=pinned(root/a.approved,a.approved_sha)
    ix=unambiguous_json(pinned(base.parent/'INDEX.json',I)); cat=unambiguous_json(pinned(base/'generated.json',C)); files=cat['files']; ip=ix['integrity']
    receipt=unambiguous_json(pinned(base.parent/'checks/sites-index.json',ip['checks/sites-index.json']))
    need(receipt['sites_sha256']==ip['generated/sites.tsv']==S and receipt['switches_sha256']==files['switches.tsv'],'cross-seal mismatch')
    need(ip['generated/generated.json']==C and files['sites.tsv']==S and cat['inputs']['functions']==F and cat['inputs']['client']==PE,'bad baseline provenance')
    phase=root/'runs/sho-wave1-913311e/output'; w39=root/'runs/sho-source-labels-913311e'
    pe=pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',PE); sec=pe_sections(pe); audit_holds(pe,sec)
    labels=dicts(pinned(w39/'labels.tsv',LABELS),LH); refs=dicts(pinned(w39/'refs.tsv',REFS),['source_line','export_line'])
    binding=dicts(pinned(phase/'BindingIndex/bindings_ext.tsv',W1B)); source=dicts(pinned(phase/'ApiReach/sites.tsv',W1S))
    cold=lambda name:pinned(base/name,files[name]); targets={hexint(l['target']) for l in labels}
    f=owner_table(pinned(root/'runs/sho-script-owners-913311e/export/functions.tsv',F),FH); gf=owner_table(cold('functions.tsv'),GH)
    raw=cold('sites.tsv'); b,info,swept,site_edges,totals,holes=census_sites(raw,targets,f)
    need(set(totals)==set(f)|{0} and all(totals[k]==[*map(int,v[6:]),int(v[4])] for k,v in gf.items()),'W38 per-owner totals')
    need(sum(v[0] for v in totals.values())==receipt['rows'] and len({x[0]>>16 for x in swept})==receipt['bands'],'baseline row/band counts')
    oldblocks,oldedges=extract_program(cold('program.cpp'))
    compare(swept,oldblocks,'all W38 partition boundaries');compare(site_edges,[x[:3] for x in oldedges],'all W38 active edges')
    compare({k:v[:6] for k,v in gf.items()},f,'W22/38 complete owner identity'); need({x[2] for x in oldblocks if x[0]==x[2]}==set(f),'old entry set')
    spans={e:candidate_body(e,rs) for e,rs in b.items()}; pool={}; head={}
    for e,d in PAIRS.items():
        label=[l for l in labels if d<=hexint(l['target'])<e+9];need(len(label)==1,'unknown alias in envelope')
        l,=label; bi=binding[int(l['line'])-2]; need((l['source'],l['scope'],l['role'],hexint(l['target']))==('exports','BigWorld','method',e) and [bi[k] for k in ('module','member','kind','target_va','registration_va')]==[l[k] for k in ('scope','name','role','target','witness')], 'W1/W39 join')
        need(e not in f and b[e][e][0:4]==(4,3,'MOV','native') and b[e][e+4][0]==5 and b[e][e+4][2:5]==('JMP','branch',d),'entry shape')
        pool[e]=[hex(e),l['name'],l['witness'],bi['crt_slot_va'],hex(d),fmt_spans(spans[e])];head[e]=int(l['line'])
    sel=selected(approval,pool,WORDS)
    pf=dict(f); pg=dict(gf); additions=[]; addededges=[]; heldrows=[]
    for e,rs in b.items():
        x=sum(r[0] for r in rs.values()); n=len(rs); ops=sum(r[1] for r in rs.values()); retained=sum(r[3]=='stop' and r[5]!='call-unowned-resume' for r in rs.values())
        row=[f'{e:08x}',f'FUN_{e:08x}','0','DEFAULT',str(x),fmt_spans(spans[e]),str(n),str(ops),str(retained)]; additions.append([hex(e), 'selected' if e in sel else 'unowned',*row])
        if e in sel: pf[e]=row[:6];pg[e]=row
        for pc,(size,op,form,k,t,w) in rs.items():
            if form!='CALL': continue
            if w=='call-unowned-resume': need(size==5 and t in f and f[t][2]=='0' and pc+size in rs,'unproved old call disposition')
            if w=='call-unowned-resume' and e in sel:addededges.append((pc,t,pc+size,''))
            heldrows.append([hex(e),hex(pc),hex(t) if t else '',hex(pc+size),w,'ordinary-call' if w=='call-unowned-resume' and e in sel else w])
    pf=dict(sorted(pf.items()));pg=dict(sorted(pg.items())); pown=pack(FH,pf.values()); pfunc=pack(GH,pg.values()); sites_sha=project_site_digest(raw,b,sel); del raw
    pb,shifts=block_project(oldblocks,b,sel); pedges=sorted(oldedges+addededges); need({a for a,z,o,s in pb if a==o}==set(pf), 'true fn starts')
    # All scoped starts get physical checks, including unlabelled lower components and every held case.
    actual_info=dict(info); post_kinds={}
    for e,rs in b.items():
        for t,(size,ops,form,kind,dest,why) in rs.items():
            actual_info[t]=(size,ops,0,kind)
            post_kinds[t]='call' if e in sel and why=='call-unowned-resume' else kind
    links=band_links(base,files,actual_info,oldblocks); starts=[x[0] for x in pb]; projected={}; pinfo={}
    for t,(s,k,line) in links.items():
        blk=location(t,pb,starts); projected[t]=(blk[3],k,line+sum(delta for loc,delta in shifts[t>>16] if loc<=t)); n,ops,old,kind=actual_info[t];pinfo[t]=(n,ops,blk[2],post_kinds.get(t,kind))
    gaps=[(hexint(r['start']),hexint(r['end_exclusive'])) for r in dicts(cold('gaps.tsv'))]
    compare(holes,gaps,'all cold inter-site gaps')
    ll=label_join(labels,links,projected,oldblocks,pb,f,pf,gaps,sec)
    old_locs=pack('target status owner band line'.split(),([hex(t),v[0],v[1],v[3],v[4]] for (t,_),v in sorted(ll.items())))
    compare(old_locs,pinned(w39/'checks/locations38.tsv','185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a'),'rebuilt W39/W38 cold coordinates')
    case_rows=[]
    for e,rs in b.items():
        for t,(size,ops,form,kind,dest,why) in rs.items():
            sym0,band,line0=links[t];sym1,band1,line1=projected[t];need(band==band1,'case moved bands')
            case_rows.append([hex(e),hex(t),size,ops,form,kind,post_kinds[t],hex(dest) if dest else '',why,'' if post_kinds[t]=='call' else why,'',hex(e) if e in sel else '',sym0,sym1,band,line0,line1])
    site_report=pack('entry pc size ops mnemonic before_kind after_kind target before_reason after_reason before_owner after_owner before_symbol after_symbol band before_line after_line'.split(),case_rows)
    post_metrics=json.loads(cold('program.json')); counts=post_metrics['kinds']; nsites=sum(len(b[e]) for e in sel)
    post_metrics['functions']+=len(sel);post_metrics['orphan_instructions']-=nsites;post_metrics['blocks']=len(pb); counts['stop']-=len(addededges);counts['call']+=len(addededges); post_metrics['stops']['call-unowned-resume']-=len(addededges)
    post_metrics['functions_with_stops']+=sum(int(pg[e][-1])>0 for e in sel)
    predicted=source_seals(base,files,b,sel,oldblocks,pb,oldedges,addededges)
    predicted.update({'functions.tsv':digest(pfunc),'sites.tsv':sites_sha})
    hash_report=pack(['file','before_sha256','projected_sha256'],([n,files[n],h] for n,h in sorted(predicted.items())))
    if all(trio):
        po=root/a.post; postcat=unambiguous_json((po/'generated.json').read_bytes()); pfiles=postcat['files']; computed=pinned(root/a.owners,a.owners_sha);compare(computed,pown,'W40 owners')
        need(set(pfiles)==set(files),'post file inventory differs')
        need(postcat['space']==cat['space'] and all(postcat['inputs'][k]==cat['inputs'][k] for k in ('client','listing','policy')),'post image/listing/policy differs')
        need(postcat['inputs']['functions']==digest(pown) and pfiles['sites.tsv']==sites_sha, 'post provenance')
        pinned(po/'sites.tsv',sites_sha);compare(pinned(po/'functions.tsv',pfiles['functions.tsv']),pfunc,'post functions')
        bb,ee=extract_program(pinned(po/'program.cpp',pfiles['program.cpp']));compare(bb,pb,'post blocks');compare(ee,pedges,'post active edges')
        for name, pin in predicted.items():
            need(pfiles[name]==pin,'post structural digest '+name)
            if name.startswith('bands/'):pinned(po/name,pin)
        sy=cold('link_symbols.txt').splitlines();base_sy=[x[3].encode() for x in oldblocks]; compare(sy[:len(base_sy)],base_sy,'baseline symbol list'); sy=[x[3].encode() for x in pb]+sy[len(base_sy):]
        compare(pinned(po/'link_symbols.txt',pfiles['link_symbols.txt']),b'\n'.join(sy)+b'\n','post symbols')
        compare(pinned(po/'program.json',pfiles['program.json']),(json.dumps(post_metrics,indent=2)+'\n').encode(),'post count catalog')
        compare(band_links(po,pfiles,pinfo,pb),projected,'post case lines')
        for name in ('switches.tsv','gaps.tsv','services.tsv'): need(pfiles[name]==files[name],name+' changed');pinned(po/name,files[name])
    status='before_status before_owner before_symbol before_band before_line after_status after_owner after_symbol after_band after_line'.split(); result={}
    result['labels.tsv']=pack(LH+status,([*(l[k] for k in LH),*ll[hexint(l['target']),l['role']=='type']] for l in labels));lm=defaultdict(list)
    for l in labels:
        if l['source']=='exports':lm[int(l['line'])].append(l)
    need(len(refs)==len(source),'W39 reference count'); rfix=[];wh=[]; refcounts=Counter()
    for line,(r,site) in enumerate(zip(refs,source),2):
        need(int(r['source_line'])==line,'source key'); spelling=[site[k] for k in ('script','qualified_scope','spelling','origin','call_offset')]; export=int(r['export_line'] or 0)
        if not export:need(not site['extended_target_va'],'unmapped source target');rfix.append([line,'',*spelling,'','',*(['']*10)]);continue
        x=binding[export-2]; need(all((site[k]==x[j]) for k,j in [('module','module'),('member','member'),('extended_target_va','target_va'),('registration_va','registration_va')]) and export in lm,'source/export identity')
        refcounts[export]+=1
        for l in lm[export]:rfix.append([line,export,*spelling,l['role'],l['target'],*ll[hexint(l['target']),l['role']=='type']])
    result['refs.tsv']=pack(['source_line','export_line','script','qualified_scope','spelling','origin','call_offset','role','target',*status],rfix)
    direct_counts=Counter(int(r['export_line']) for r,s in zip(refs,source) if r['export_line'] and s['origin']=='W0')
    for e in PAIRS:
        need(direct_counts[head[e]]==int(binding[head[e]-2]['direct_script_sites']),'W1 direct spelling counts')
        wh.append([*pool[e],head[e],refcounts[head[e]],sum(l['target']==hex(e) for l in labels),*ll[e,False]])
    result['methods.tsv']=pack([*AH,'export_line','w39_references','w39_aliases',*status],wh)
    result['functions.tsv']=pack(['registered_entry','selection',*GH], additions)
    result['call_sites.tsv']=pack('registered_entry pc target lexical_resume before_stop after_kind_or_stop'.split(),heldrows)
    locs=[]
    for e,ss in spans.items():
        for pc in sorted({e,*(a for a,z in ss)}):locs.append([hex(e),hex(pc),'entry' if pc==e else 'lower_component',*links[pc],*projected[pc]])
    result['parts.tsv']=pack('entry pc component before_symbol before_band before_line after_symbol after_band after_line'.split(),locs)
    summary={'approved_sha':a.approved_sha,'selected':[hex(e) for e in sorted(sel)],'post_functions_sha':digest(pfunc),'post_owners_sha':digest(pown),'post_sites_sha':sites_sha,'functions':len(pf),'new_owner_sites':nsites,'orphan_sites':post_metrics['orphan_instructions'],'blocks':len(pb),'block_roles':dict(Counter(x[3].split('_',1)[0] for x in pb)),'edges':len(pedges),'frames':sum(bool(x[3]) for x in pedges),'new_ordinary_edges':len(addededges),'existing_inbound_edges':sum(e[1] in sel for e in oldedges),'stops':counts['stop'],'label_rows':len(labels),'distinct_targets':len(targets),'changed_label_statuses':sum(aa[0]!=aa[5] for aa in ll.values()),'label_targets_before':dict(Counter(v[0] for v in ll.values())),'label_targets_after':dict(Counter(v[5] for v in ll.values())),'label_rows_after':dict(Counter(ll[hexint(l['target']),l['role']=='type'][5] for l in labels)),'changed_case_coordinates':sum(links[t][2]!=projected[t][2] for t in info),'source_rows':len(refs),'source_rows_unresolved':sum(not r['export_line'] for r in refs),'source_to_role_rows':len(rfix)}
    result['projection.json']=(json.dumps(summary,indent=2,sort_keys=True)+'\n').encode();return result,hash_report,site_report

def cli():
    p=argparse.ArgumentParser(description=__doc__,allow_abbrev=False);p.add_argument('--root',type=Path,required=True);p.add_argument('--baseline',type=Path,required=True)
    for x in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha'):p.add_argument('--'+x,required=True)
    p.add_argument('--approved',type=Path,required=True);p.add_argument('--post',type=Path);p.add_argument('--owners',type=Path);p.add_argument('--owners-sha');g=p.add_mutually_exclusive_group();g.add_argument('--emit',type=Path);g.add_argument('--verify',type=Path)
    pins=p.add_mutually_exclusive_group();pins.add_argument('--emit-hashes',type=Path);pins.add_argument('--check-hashes',type=Path)
    cases=p.add_mutually_exclusive_group();cases.add_argument('--emit-sites',type=Path);cases.add_argument('--check-sites',type=Path)
    a=p.parse_args();res,hash_report,site_report=run(a)
    if a.check_sites:compare(a.check_sites.read_bytes(),site_report,'all scoped site coordinates')
    if a.emit_sites:
        with a.emit_sites.open('xb') as dst:dst.write(site_report)
    if a.check_hashes:compare(a.check_hashes.read_bytes(),hash_report,'projected file digest ledger')
    if a.emit_hashes:
        with a.emit_hashes.open('xb') as dst:dst.write(hash_report)
    if a.emit:
        for k in res:need(not (a.emit/k).exists(),'refusing overwrite '+k)
        a.emit.mkdir(parents=True,exist_ok=True)
        for k,v in res.items():
            with (a.emit/k).open('xb') as out:out.write(v)
    if a.verify:
        for k,v in res.items():compare((a.verify/k).read_bytes(),v,k)
    print(res['projection.json'].decode().rstrip())

if __name__=='__main__':
    try:cli()
    except (KeyError,IndexError,ValueError,TypeError,OSError,struct.error) as error:sys.exit('REFUSE: '+str(error))
