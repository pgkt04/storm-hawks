"""Static W50 literal/start-label and map-ceiling verifier. Never imports project code."""
import argparse
from collections import defaultdict
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct

I45 = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
H49 = '8ecde7830d5c7b319ad4a191b42809d14646f779f936ea81207f24bc3b601da2'
GM = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
IMG = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
F6 = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
LIST = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
DIR = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
SF = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
FIELDS = 'pc owner cmp ja default load source_reg index_reg limit table remap targets selectors roots'.split()
SEQUENCE = ('CMP', 'JA', 'MOVZX', 'JMP')

def need(x, why):
    if not x:
        raise ValueError(why)

def digest(data):
    return hashlib.sha256(data).hexdigest()

def signed(path, sig):
    data = path.read_bytes()
    need(digest(data) == sig, f'digest: {path}')
    return data

def rows(data):
    return csv.DictReader(io.TextIOWrapper(io.BytesIO(data), encoding='ascii', newline=''), delimiter='\t')

def hx(s):
    return int(s, 16)

def interval(spans, lo, hi):
    return any(lo < b and a < hi for a, b in spans)

def canon(records):
    return ('\t'.join(FIELDS) + '\n' + ''.join('\t'.join(r[k] for k in FIELDS) + '\n' for r in records)).encode('ascii')

def owner_ranges(row):
    spans = [(hx(a), hx(b)+1) for a,b in (p.split('-') for p in row['inclusive_ranges'].split(';'))]
    need(spans == sorted(spans) and all(a < b for a,b in spans) and all(b <= c for (_,b),(c,_) in zip(spans,spans[1:])) and sum(b-a for a,b in spans) == int(row['body_byte_count']), 'invalid inclusive owner extents')
    return spans

def owner_tile(spans, original, active, owner):
    selected = set()
    for lo,hi in spans:
        at = lo
        while at < hi:
            ob = original.get(at)
            r = active.get(at)
            need(ob and r and hx(r['owner']) == owner and ob[1] == int(r['size']) and ob[2] == r['mnemonic'] and len(ob[3]) == int(r['ops']) and 0 < ob[1] <= hi-at, f'non-tiling start {at:#x}')
            selected.add(at)
            at += ob[1]
    need(selected == {a for a,r in active.items() if r['owner'] == hex(owner)}, 'active owner adds/removes original starts')
    need(selected == {a for a in original if any(lo<=a<hi for lo,hi in spans)}, 'extra original interior start')
    return selected

def ensure_labels(words, default, starts):
    need(all(a in starts for a in (*words, default)), 'table/default is not an exact original same-owner start')

def text_section(image):
    pe, = struct.unpack_from('<I',image,60)
    need(image[:2] == b'MZ' and image[pe:pe+4] == b'PE\0\0' and struct.unpack_from('<H',image,pe+4)[0] == 0x14c,'PE signature/machine')
    opt = pe+24
    need(struct.unpack_from('<H',image,opt)[0] == 0x10b,'not PE32')
    base, = struct.unpack_from('<I',image,opt+28)
    head = opt+struct.unpack_from('<H',image,pe+20)[0]
    text = []
    for i in range(struct.unpack_from('<H',image,pe+6)[0]):
        name, vs, rva, rs, raw = struct.unpack_from('<8s4I',image,head+i*40)
        if name == b'.text\0\0\0':
            need(raw+rs <= len(image) and vs>0, 'bad PE text span')
            text.append((base+rva, raw, min(rs,vs)))
    need(len(text) == 1,'ambiguous PE .text')
    return text[0]

def page_table(data, meta):
    blob = data.split('constexpr Page records[] = {\n',1)[1].split('\n};',1)[0]
    pages = {}
    for line in blob.splitlines():
        m = re.fullmatch(r'    \{(0x[0-9a-f]+), Rights::(read|read_write), (?:prefix\(page_([0-9a-f]+)\)|\{\})\},',line)
        need(m,'unrecognized page record')
        base = hx(m[1]); need(base not in pages and (not m[3] or hx(m[3]) == base), 'duplicate/misbound page')
        pages[base] = m[2]
    expected = {}
    size = meta['page_size']
    need(size == 4096 and meta['image_sha256'] == IMG and 'std::span<const Page> pages() noexcept { return records; }' in data, 'physical page witness')
    for s in meta['sections']:
        at = hx(s['va']); need(at%size == 0 and s['name'] != '.text','unapproved page section')
        for page in range(at,at+s['virtual_size'],size):
            need(page not in expected,'overlapping section records'); expected[page]=s['rights']
    need(pages == expected and len(pages) == meta['pages'], 'physical page inventory differs from section inventory')
    return [(a,a+size) for a in pages]

def literal_span(table,remap,limit,gaps,stream,image,section,mapped,listed):
    end = remap+limit+1
    need(0 < limit and 0 <= table < remap and table%4 == 0 and (remap-table)%4 == 0,'invalid dword/byte span geometry')
    need(not interval(mapped,table,end), 'physical page intersects literal span')
    need(not interval(listed,table,end), 'instruction overlaps literal span')
    matches = [(lo,hi,off) for lo,hi,off in gaps if lo<=table<end<=hi]
    need(len(matches) == 1,'not wholly inside one signed gap')
    lo,hi,off = matches[0]
    va,raw,size = section
    need(va<=lo<hi<=va+size,'gap not file-backed PE text')
    need(stream[off:off+hi-lo] == image[raw+lo-va:raw+hi-va], 'complete original/gap bytes differ')
    body = stream[off+table-lo:off+end-lo]
    words = [a for a, in struct.iter_unpack('<I',body[:remap-table])]
    selectors = body[remap-table:]
    need(len(selectors)==limit+1, 'short literal selectors')
    return words,selectors,{'start':hex(lo),'end_exclusive':hex(hi),'stream_offset':off,'pe_file_offset':raw+lo-va,'gap_sha256':digest(stream[off:off+hi-lo]),'literal_sha256':digest(body)}

def read_gap_stream(data,stream):
    out=[]; offset=0
    for r in rows(data):
        a,b = hx(r['start']),hx(r['end_exclusive']); n=int(r['bytes'])
        need((not out or out[-1][1]<=a) and b-a == n and n>0 and offset+n<=len(stream) and digest(stream[offset:offset+n])==r['sha256'],'gap restoration index')
        out.append((a,b,offset)); offset+=n
    need(offset==len(stream),'extra unlisted payload')
    return out

def checked_stop(line,pc,ops):
    pre,sep,encoded = line.partition(' // ')
    need(sep and pre==f'return stop({hex(pc)},"JMP","indirect-or-local-branch");' and json.loads(encoded)==ops, 'JMP must be an explicit original-op stop, not dispatch')

def physical_load(lines, symbol, source_reg, index_reg):
    expected=[f'void {symbol}(Client& m,u32 pc,Word p0) {{','Step s(m,pc,7);',f'[[maybe_unused]] const Word t0=add(s.reg({source_reg},4),p0,32);','[[maybe_unused]] const Word t1=s.load(t0,1);',f's.put({index_reg},4,zext(t1,8,32));','s.retire();','}']
    need([s.strip() for s in lines]==expected,'MOVZX no longer has checked byte load before put/retire')

def check_post(post, sha, catalog, manifest, expected):
    def unique(pairs):
        result=dict(pairs); need(len(result)==len(pairs),'ambiguous signed catalog field'); return result
    c = json.loads(signed(post/'review/catalog.json', sha),object_pairs_hook=unique)
    need({k:v for k,v in c.items() if k!='files'}=={k:v for k,v in catalog.items() if k!='files'},'catalog authority/links changed')
    a,b = catalog['files'],c['files']
    need(set(b)==set(a)|{'remaps.tsv'} and {k for k in a if a[k]!=b[k]}=={'query.py'},'review payload allowlist')
    signed(post/'source-manifest.json', catalog['source_manifest'])
    for k,v in manifest['files'].items():
        signed(post/k,v)
    for k,v in b.items():
        data=signed(post/'review'/k,v)
        if k=='remaps.tsv': need(data==expected,'remaps differ from independent ordered originals')
    names={p.relative_to(post).as_posix() for p in post.rglob('*') if p.is_file()}
    need(names==set(manifest['files'])|{'source-manifest.json','review/catalog.json'}|{'review/'+k for k in b},'unexpected missing/extra physical files')

def derive(root,base,snap,baseline_sha,snapshot_sha):
    need((baseline_sha,snapshot_sha)==(H49,I45),'unknown preflight anchors')
    index=json.loads(signed(snap/'INDEX.json',I45)); need(index['input_sha256']==IMG and index['integrity']['generated/generated.json']==GM,'snapshot link')
    g=snap/'generated'; gm=json.loads(signed(g/'generated.json',GM)); gf=gm['files']; inp=gm['inputs']
    need((inp['client'],inp['listing'])==(IMG,LIST),'generator origin')
    catalog=json.loads(signed(base/'review/catalog.json',H49)); manifest=json.loads(signed(base/'source-manifest.json',SF))
    need(catalog['source_manifest']==SF and catalog['linked_index']==manifest['snapshot_index_sha256']==I45 and catalog['runtime_authority'] is False and catalog['observed_gameplay'] is False and manifest['live_clearance'] is False,'authority/source anchors')
    def gen(name): return signed(g/name,gf[name])
    def review(name): return signed(base/'review'/name,catalog['files'][name])
    def source(name): return signed(base/name,manifest['files'][name])
    def physical(name):
        need(gf[name]==manifest['files']['generated/'+name],f'generated source receipt {name}')
        return source('generated/'+name)
    def same_review(name):
        need(gf[name]==catalog['files'][name],f'generated/review receipt: {name}')
        return review(name)
    f=json.loads(review('frontiers.json')); need(f['linked_index']==I45 and f['runtime_authority'] is False and f['observed_gameplay'] is False,'frontier authority')
    tails=defaultdict(list); paths=0; indirect=set()
    for entry,record in f['roots'].items():
        for s in record['first_stops']:
            paths+=1
            t=tuple(map(hx,s['path'][-4:])); need(t[-1]==hx(s['va']) and s['path'][0]==entry,'path endpoints'); tails[t].append((hx(entry),s))
            if (s['cause'],s['kind'],s['mnemonic'],s['reason'])==('emitted-stop','stop','JMP','indirect-or-local-branch'): indirect.add(t)
    wanted={hex(a).encode('ascii') for t in tails for a in t}; heads={}; signed_sites=gen('sites.tsv'); names=signed_sites[:signed_sites.index(b'\n')].decode('ascii').split('\t')
    for ln in io.BytesIO(signed_sites):
        k=ln[:ln.index(b'\t')]
        if k not in wanted: continue
        r=dict(zip(names,ln.rstrip(b'\r\n').decode('ascii').split('\t'),strict=True)); a=hx(r['va']); need(a not in heads,'duplicate suffix site'); heads[a]=r
    groups={t:items for t,items in tails.items() if tuple(heads[a]['mnemonic'] for a in t)==SEQUENCE}
    need(paths==7357 and set(groups)<=indirect and sorted(len(v) for v in groups.values())==[1,4,84,317],'named cut coverage')
    owners={hx(heads[t[-1]]['owner']) for t in groups}
    original_path=root/'runs/sho-init-913311e/export/functions.tsv'; export=root/index['export']
    def owners_only(data): return {hx(r['entry_va']):r for r in rows(data) if hx(r['entry_va']) in owners}
    original_owners=signed(original_path,F6)
    orig=owners_only(original_owners); repaired=owners_only(signed(export/'functions.tsv',inp['functions'])); functions=owners_only(same_review('functions.tsv'))
    need(orig==repaired and set(orig)==owners,'W6 original owner confirmation')
    ext={o:owner_ranges(r) for o,r in orig.items()}
    for o in owners: need(all(functions[o][k]==v for k,v in orig[o].items()),'W45 owner label/range changed')
    member_dir=rows(signed(export/'indexed/sho.text.jsonl.gz.tsv',DIR)); listing=signed(export/'indexed/sho.text.jsonl.gz',LIST); original={}; active={}; cpp={}
    owner_bands={b for spans in ext.values() for lo,hi in spans for b in range(lo&~65535,hi,65536)}
    for m in member_dir:
        band=hx(m['band_va']);
        if band not in owner_bands: continue
        offset=int(m['file_offset']); raw=gzip.decompress(listing[offset:offset+int(m['compressed_bytes'])]); count=0
        for ln in raw.splitlines():
            a=int(ln[1:ln.index(b',')]); need((a&~65535)==band,'member address')
            # Keep each original start/extent in a reviewed band, but only parse owner operations.
            if any(lo<=a<hi for spans in ext.values() for lo,hi in spans): row=json.loads(ln)
            else: row=(a,int(ln.split(b',',2)[1]))
            need(a not in original,'duplicate original start'); original[a]=row; count+=1
        need(count==int(m['instructions']),'incomplete member')
        stem=f'bands/{band:08x}'; cpp[band]=physical(stem+'.cpp').decode('ascii').splitlines()
        for r in rows(review(stem+'.tsv')):
            a=hx(r['va']); need(a not in active,'duplicate active start'); active[a]=r
    starts={o:owner_tile(ext[o],original,active,o) for o in owners}
    # The generated sites ledger and per-band review ledgers agree for every owner row.
    starts_all=set.union(*starts.values()); site_fields=set(next(iter(active.values())))-{'line'}
    prefix=tuple((hex(b)[2:-4]).encode('ascii') for b in sorted(owner_bands)); seen=set()
    for ln in io.BytesIO(signed_sites):
        if not ln.startswith(prefix,2): continue
        fields=ln.rstrip(b'\r\n').decode('ascii').split('\t'); a=hx(fields[0]);
        if a in starts_all:
            r=dict(zip(('va','size','ops','owner','mnemonic','kind','target','reason'),fields,strict=True))
            need(a not in seen and all(r[k]==active[a][k] for k in site_fields),'snapshot site mismatch'); seen.add(a)
    need(seen==starts_all,'missing active site')
    image=signed(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMG); section=text_section(image)
    stream=gen('unlisted.bin'); gaps=read_gap_stream(same_review('gaps.tsv'),stream)
    page_meta=json.loads(gen('image_data.json')); need(page_meta['source_sha256']==gf['image_data.cpp'],'page source link')
    mapped=page_table(physical('image_data.cpp').decode('ascii'),page_meta)
    switches=list(rows(same_review('switches.tsv'))); held=list(rows(review('mixed/tables.tsv')))
    held_sites=set(); held_ranges=[]
    retained_ranges=[(hx(r['table']),hx(r['table'])+4*len(r['targets'].split(','))) for r in switches+held]
    hpp=physical('observed_header_fields.hpp').decode('ascii')
    header_rows=hpp.split('inline constexpr HeaderField observed[] = {\n',1)[1].split('\n};',1)[0].splitlines()
    headers=[]
    for row in header_rows:
        m=re.fullmatch(r'    \{(0x[0-9a-f]+)u, (0x[0-9a-f]+)u, (\d+)u, 0x[0-9a-f]+u\},',row); need(m,'static header field syntax'); headers.append((hx(m[1]),hx(m[2]),int(m[3])))
    blocks=defaultdict(list); pro=physical('program.cpp'); block_rows=pro.split(b'static constinit const Block blocks[] = {\n',1)[1].split(b'\n};',1)[0]
    for ln in block_rows.splitlines():
        a,z,o,sym=ln[1:-2].decode('ascii').split(','); owner=hx(o)
        if owner in owners: blocks[owner].append((hx(a),hx(z),sym))
    for owner,spans in ext.items():
        pos=0
        for a,z in spans:
            cursor=a
            while cursor<z:
                lo,hi,symbol=blocks[owner][pos]; need(lo==cursor and lo<hi<=z and symbol==('&fn_' if lo==owner else '&part_')+f'{lo:08x}','physical dispatch block tiling'); cursor=hi; pos+=1
                n=int(active[lo]['line']); need(cpp[lo&~65535][n-3:n-1]==[f'Transfer {symbol[1:]}([[maybe_unused]] Client& m,u32 pc) {{','switch(pc) {'],'block source label')
        need(pos==len(blocks[owner]),'extra dispatch block')
    for layer in ('methods','helpers','mixed'):
        lm=json.loads(review(layer+'/manifest.json')); need(lm['runtime_authority'] is False and lm['linked'] is False,'held domain authority')
        for r in rows(review(layer+'/sites.tsv')):
            a=hx(r['va']); held_sites.add(a); held_ranges.append((a,a+int(r['size'])))
    need(json.loads(gen('program.json'))['offline_unlisted']==index['program']['offline_unlisted']==[],'unlisted memory retention changed')
    kindex={r['symbol']:r for r in rows(review('kernels.tsv')) if r['domain']=='active'}
    evidence=[]; records=[]; listed=[(a,a+r[1]) for a,r in original.items()]; active_ext=[(a,a+int(r['size'])) for a,r in active.items()]; anchored={}
    for t,items in sorted(groups.items(),key=lambda kv:kv[0][-1]):
        c,j,l,pc=t; owner=hx(active[pc]['owner']); cs,js,ls,ps=(original[a] for a in t); co,jo,lo,po=(r[3] for r in (cs,js,ls,ps))
        need(all(a+original[a][1]==b for a,b in zip(t,t[1:])) and set(t)<=starts[owner],'noncontiguous/cross-owner quartet')
        need([active[a]['kind'] for a in t]==['native','branch','native','stop'] and not active[pc]['target'] and active[pc]['reason']=='indirect-or-local-branch','quartet authority')
        need(tuple(q[0] for q in lo)==('INT_ADD','LOAD','INT_ZEXT') and tuple(q[0] for q in po)==('INT_MULT','INT_ADD','LOAD','BRANCHIND'),'indexed listing tags')
        source_reg=lo[0][2][0][1]; index_reg=lo[2][1][1]; remap=lo[0][2][1][1]; table=po[1][2][0][1]
        need(lo[0][2]==[['register',source_reg,4],['const',remap,4]] and lo[1][1][2]==1 and lo[1][2]==[['space','ram',0],lo[0][1]] and lo[2][1]==['register',index_reg,4] and lo[2][2]==[lo[1][1]],'load typed fields')
        need(po[0][2]==[['register',index_reg,4],['const',4,4]] and po[1][2]==[['const',table,4],po[0][1]] and po[2][1][2]==4 and po[2][2]==[['space','ram',0],po[1][1]] and po[3][1:]==[None,[po[2][1]]],'jump typed fields')
        less=next(q for q in co if q[0]=='INT_LESS'); src,imm=less[2]; limit=imm[1]; need(imm==['const',limit,4] and (src==['register',source_reg,4] or co[0]==['COPY',src,[['register',source_reg,4]]]),'cmp operand link')
        default=jo[-1][2][0][1]; need(jo[-1][0]=='CBRANCH' and jo[-1][2][0]==['ram',default,4] and active[j]['target']==hex(default),'default literal link')
        words,selectors,restored=literal_span(table,remap,limit,gaps,stream,image,section,mapped,listed)
        need(not interval(active_ext,table,remap+limit+1),'literal span intersects active source site'); ensure_labels(words,default,starts[owner]); labels=set(words)|{default}|set(t)
        need(labels.isdisjoint(held_sites) and all(hx(r['pc']) not in t for r in switches+held),'ambiguous detached label or indexed dispatch')
        end=remap+limit+1
        need(not interval(retained_ranges,table,end) and not interval(held_ranges,table,end),'retained/held extent intersects literal span')
        need(all(a!=l and not (b<end and table<b+n) for a,b,n in headers),'observed header exception')
        def case(a):
            row=active[a]; n=int(row['line']); lines=cpp[a&~65535]; addr=hex(a)
            need(lines[n-1:n+1]==[f'case {addr}:',f'// guest {addr} size={row["size"]} ops={row["ops"]} kind={row["kind"]}'],f'physical case {addr}')
            return lines[n+1]
        for a in starts[owner]: case(a)
        checked_stop(case(pc),pc,po)
        need(re.fullmatch(rf'return branch\({hex(owner)},{hex(default)},{hex(l)},op_JA_[0-9a-f]{{16}}\(m,{hex(j)}\)\);',case(j)), 'JA physical labels')
        need(re.fullmatch(rf'op_CMP_[0-9a-f]{{16}}\(m,{hex(c)},{hex(limit)}u,.+\);',case(c)),'CMP bound source')
        loadcall=re.fullmatch(rf'(op_MOVZX_[0-9a-f]{{16}})\(m,{hex(l)},{hex(remap)}u\);',case(l)); need(loadcall,'load literal argument')
        symbol=loadcall[1]; op_defs={}
        for a,name in zip(t[:3],SEQUENCE[:3],strict=True):
            sym=re.search(r'op_'+name+r'_[0-9a-f]{16}',case(a))[0]; kr=kindex[sym]; kp=kr['path']; first,last=int(kr['line']),int(kr['end'])
            lines=physical(kp.removeprefix('generated/')).decode('ascii').splitlines()[first-1:last]; block='\n'.join(lines)
            need(f'{sym}(Client& m,u32 pc' in lines[0] and f'Step s(m,pc,{original[a][1]});' in block and lines[-1]=='}','operation definition signature/extent')
            if name=='MOVZX': physical_load(lines,symbol,source_reg,index_reg)
            elif name=='CMP': need(f's.reg({source_reg},4)' in block and 's.set_flag(512,less(' in block and 's.retire();' in block,'CMP operand source')
            else: need('bool_or(s.flag(512),s.flag(518))' in block and 'return taken;' in block,'JA operand source')
            op_defs[name]=f'{kp}:{first}-{last}'
        roots=sorted({root for root,s in items}); need(len(roots)==len(items) and all(s['cause']=='emitted-stop' and all(s[k]==heads[pc][k] for k in names) and s['checkpoint'] is None and s['destination'] is None for _,s in items),'unsupported cut annotations')
        fields=tuple(map(hex,(pc,owner,c,j,default,l,source_reg,index_reg,limit,table,remap)))+(','.join(map(hex,words)),selectors.hex(),','.join(map(hex,roots)))
        record=dict(zip(FIELDS,fields,strict=True)); records.append(record)
        va,raw,section_size=section; qualified=[]
        for a in sorted(set(words)|{default}):
            size=original[a][1]; offset=raw+a-va; need(va<=a<a+size<=va+section_size,'label not original file-backed text')
            qualified.append({'va':hex(a),'size':size,'pe_file_offset':offset,'original_bytes':image[offset:offset+size].hex(),'mnemonic':original[a][2],'source_line':int(active[a]['line'])})
        evidence.append(dict(record=record,root_cut_count=len(roots),owner_instructions=len(starts[owner]),owner_ranges=orig[owner]['inclusive_ranges'],owner_bytes=int(orig[owner]['body_byte_count']),original_word_count=len(words),distinct_words=len(set(words)),selector_byte_count=len(selectors),qualified_labels=qualified,operation_definitions=op_defs,physical_lines={hex(a):int(active[a]['line']) for a in t},gap=restored))
    proofs={'tools/lift/whole/image.cpp':['for (const auto& page : image_detail::pages())','staged.map_page(setup, page.va, page.rights, page.initial, first)'], 'tools/lift/whole/program.cpp':['throw Blocked{pc, instruction, reason};','"unlisted bytes"','"orphan or cross-owner jump"'], 'tools/lift/integer/machine.hpp':['auto status = machine.ram.load(site, where, result);','if (status != Status::ok) throw Fault{Stop::memory, site.va, status};','case 1: return read<u8>(u32(where));','machine.regs = next;'], 'tools/lift/guest_memory.hpp':['const auto it = pages_.find(static_cast<u32>(address) / page_size);','if (it == pages_.end())','? denied : unmapped;']}
    for name,needles in proofs.items():
        text=iter(enumerate(source(name).decode('utf-8').splitlines(),1));anchored[name]={s:next(i for i,l in text if s in l) for s in needles}
    # Original body ranges settle ownership even across split owners; neither neighboring owners
    # nor an unlisted span can be silently promoted into the four bodies.
    all_ext=[(a,b,hx(r['entry_va'])) for r in rows(original_owners) for a,b in owner_ranges(r)]
    for r,group in zip(records,evidence,strict=True):
        owner=hx(r['owner']); table=hx(r['table']); end=hx(r['remap'])+hx(r['limit'])+1
        need(all(not interval(ext[owner],a,b) for a,b,o in all_ext if o!=owner),'overlap with other original owner')
        need(all(not (a<end and table<b) for a,b,o in all_ext),'literal span claimed by original owner')
        group['final_word_equals_default']=r['default']==r['targets'].split(',')[-1]
        group['dispatch_blocks']=[(hex(a),hex(z),sym[1:]) for a,z,sym in blocks[owner]]
        group['retained_range_overlap']=False; group['header_exception']=False
    pcs={r['pc'] for r in records}; words={x for r in records for x in r['targets'].split(',')}
    preexisting=defaultdict(int)
    for cr in rows(review('contacts.tsv')):
        need(cr['pc'] not in pcs,'indirect cut fabricated as a contact edge')
        if cr['target'] in words: preexisting[cr['kind']]+=1
    return catalog,manifest,records,dict(snapshot=I45,baseline=H49,source_manifest=SF,authority=False,observed_gameplay=False,paths=paths,all_suffixes=len(tails),indirect_jump_suffixes=len(indirect),page_count=len(mapped),page_sections=page_meta['sections'],offline_unlisted=[],active_switch_rows=len(switches),detached_mixed_table_rows=len(held),prior_contact_rows_at_cut=0,prior_contacts_mentioning_target=dict(preexisting),runtime_source_anchors=anchored,groups=evidence)

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    for k in ('root','baseline','baseline-sha','snapshot','snapshot-sha'): ap.add_argument('--'+k,required=True)
    ap.add_argument('--post'); ap.add_argument('--post-sha'); ap.add_argument('--evidence',type=Path); ap.add_argument('--expected-tsv',type=Path)
    a=ap.parse_args(); root=Path(a.root); need(bool(a.post)==bool(a.post_sha),'both post path and post digest required')
    catalog,manifest,records,evidence=derive(root,root/a.baseline,root/a.snapshot,a.baseline_sha,a.snapshot_sha)
    expected=canon(records); evidence['expected_tsv_sha256']=digest(expected)
    if a.post: check_post(root/a.post,a.post_sha,catalog,manifest,expected); evidence['post_catalog']=a.post_sha
    if a.evidence: a.evidence.write_bytes((json.dumps(evidence,indent=2)+'\n').encode('utf-8'))
    if a.expected_tsv: a.expected_tsv.write_bytes(expected)
    print(json.dumps({'status':'OK','mode':'post' if a.post else 'pre','remaps_sha256':digest(expected),'cuts':len(records),'owner_sites':[r['owner_instructions'] for r in evidence['groups']],'word_counts':[r['original_word_count'] for r in evidence['groups']],'selector_lengths':[r['selector_byte_count'] for r in evidence['groups']],'page_count':evidence['page_count'],'runtime_authority':False}))

if __name__=='__main__': main()
