"""Pinned static data inspection only; never imports project code or decodes/executes guest code."""
import argparse
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import struct

I='33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
S='771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
C='1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
R='2ef674c37a07f9a6603bcd3e6dd65886ed81d910f8ebb416258b7cb26968e98a'
O='bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
G='b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435'
IMG='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
P43='011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
M44='961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'
R43='d6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
P42='6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
A42='77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
LABEL='18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
PINS={
 'trial':('seeds.tsv','32f069712665504bb20ee29febb5d17131f0577eb676141a22bda8d0fb04208c','b8d9ad80f049ddb78eba5f9386aa2aa1866b453816a7ea331d7e3f96a920c741','add9ce887885527673427bf21e07bb3ac72c13f1ef27f5069f5e5135c7a0d640'),
 'second':('secondary.tsv','6017ec3a5e51d863f14b8384c63ebc81832b1c3d6832b826a9a6a7bfdba0fefa','e45d3684864ebfcce805ae9970a1c78a594af1f41cda383c3a30203d35063c9b','3f780ada9e77edb1c36d7b80de350457dfcb7d77866b9a04494175fb59262681')}

def require(test, message):
    if not test: raise ValueError(message)

def digest(data): return sha256(data).hexdigest()
def sealed(data, expected, label):
    require(digest(data)==expected,'content seal: '+str(label)); return data

def pin(path, expected): return sealed(path.read_bytes(),expected,path)
def obj(x): return json.loads(x)
def compact(x): return json.dumps(x,ensure_ascii=True,separators=(',',':')).encode('ascii')
def hx(x): return int(x,16)
def uint(x,hi): return type(x) is int and 0<=x<=hi

def table(data): return list(csv.DictReader(io.StringIO(data.decode('ascii')),delimiter='\t'))
def tsv(head,rows): return ('\n'.join('\t'.join(map(str,row)) for row in [head,*rows])+'\n').encode('ascii')
def ranges(s): return [(hx(a),hx(b)+1) for a,b in (p.split('-') for p in s.split(';'))]
def canon_hex(s):
    require(type(s) is str,'hex string'); result=bytes.fromhex(s); require(result.hex()==s,'noncanonical hex'); return result

class Image:
    def __init__(self,data):
        self.data=data; u16=lambda p:struct.unpack_from('<H',data,p)[0];u32=lambda p:struct.unpack_from('<I',data,p)[0]
        require(data[:2]==b'MZ','MZ'); p=u32(0x3c);require(data[p:p+4]==b'PE\0\0' and u16(p+4)==0x14c,'PE32 machine');o=p+24
        require(u16(o)==0x10b,'PE32 optional header');base=u32(o+28);s=o+u16(p+20);self.sections=[]
        for i in range(u16(p+6)):
            name,vs,rva,rs,rp=struct.unpack_from('<8sIIII',data,s+i*40); self.sections.append((base+rva,base+rva+min(vs,rs),rp,name.rstrip(b'\0').decode('ascii')))
    def offset(self,a,n):
        hits=[(rp+a-low,name) for low,high,rp,name in self.sections if low<=a<a+n<=high]; require(len(hits)==1,'not exactly one file-backed PE span');return hits[0]
    def bytes(self,a,n,section=None):
        off,name=self.offset(a,n);require(section is None or name==section,'unexpected PE section');bs=self.data[off:off+n];require(len(bs)==n,'truncated PE span');return bs

def merged(spans):
    out=[]
    for a,b in sorted(spans):
        if out and a<=out[-1][1]: out[-1]=(out[-1][0],max(b,out[-1][1]))
        else: out.append((a,b))
    return out

class Spans:
    def __init__(self,spans): self.v=merged(spans);self.a=[x for x,y in self.v]
    def overlaps(self,a,b):
        i=bisect_left(self.a,b)-1;return i>=0 and self.v[i][1]>a

def cut(start,gap_end,next_entries):
    i=bisect_right(next_entries,start);return min(gap_end,next_entries[i]) if i<len(next_entries) else gap_end

def seed_rows(raw):
    lines=table(raw);result={}
    for t in lines:
        e,l,g,h=(hx(t[k]) for k in ('entry','limit','gap','end')); cells=tuple(map(hx,t['cells'].split(',')))
        require(e not in result and g<=e<l<=h and tuple(sorted(set(cells)))==cells,'invalid seed geometry or duplicate references');result[e]=(l,g,h,cells)
    require(list(result)==sorted(result),'seed order');return result

def roster(raw):
    vals=table(raw);result={hx(t['entry']):ranges(t['ranges']) for t in vals};require(len(vals)==len(result),'duplicate roster entry');return result

def label(s):return type(s) is str and bool(s) and s.isascii() and s.isprintable()
def varnode(n,out=False):
    require(type(n) is list and len(n)==3,'varnode shape');tag,v,z=n
    require(tag in ('const','register','ram','unique') and (not out or tag!='const') and uint(v,(1<<64)-1) and uint(z,0x7fffffff) and z,'varnode tag, offset, width or output')

def typed(ops,selector):
    require(type(ops) is list,'operations list');memory=[]
    for slot,op in enumerate(ops):
        require(type(op) is list and len(op)==3 and label(op[0]) and type(op[2]) is list,'operation shape');name,out,args=op
        if out is not None:varnode(out,True)
        if name in ('LOAD','STORE'):
            require(len(args)==(2 if name=='LOAD' else 3) and (out is None)==(name=='STORE'),'memory shape')
            tok=args[0];require(type(tok) is list and len(tok)==3 and tok[:2]==['space','ram'] and uint(tok[2],0),'not a ram space selector');memory.append((slot,name));args=args[1:]
        for n in args:varnode(n)
    require(len(memory)==len(selector) and all(1<=w<=8 for w in selector),'selector count or width');return [(slot,name,w) for (slot,name),w in zip(memory,selector)]

def direct(row,raw):
    pc,n,m,ops=row
    if m!='CALL' or not raw.startswith(b'\xe8'):return None
    require(n==len(raw)==5 and ops and ops[-1][0]=='CALL' and sum(o[0]=='CALL' for o in ops)==1,'not a single terminal direct CALL record');name,out,args=ops[-1]
    require(out is None and type(args) is list and len(args)==1 and len(args[0])==3,'direct CALL shape');tag,dst,width=args[0]
    require(tag=='ram' and width==4 and uint(dst,0xffffffff),'direct CALL ram operand')
    # Signed displacement is an address-field comparison, not an interpretation of the instruction.
    require(int.from_bytes(raw[1:],'little',signed=True)==dst-(pc+5),'E8 displacement differs from typed address');return dst

def coverage(entry,end,spans):
    here=entry
    for a,b in spans:
        require(a==here and b>a,'hole, overlap or unordered rows');here=b
    require(here==end,'row union does not equal complete extent')

def packet(line,im):
    e,row,sel,raw=obj(line);pc,n,m,ops=row;require(uint(e,0xffffffff) and uint(pc,0xffffffff) and uint(n,15) and n and label(m),'record envelope');widths=canon_hex(sel);code=canon_hex(raw)
    require(len(code)==n and im.bytes(pc,n,'.text')==code,'original .text mismatch');mem=typed(ops,widths);return e,row,widths,code,mem

def controls():
    # Entirely invented labels, addresses, offsets and widths; no game packet is mutated or evaluated.
    good=[['LOAD',['unique',1,3],[['space','ram',0],['register',1,4]]],['STORE',None,[['space','ram',0],['register',2,4],['unique',7,3]]]]
    cell=[100,5,'CALL',[['CALL',None,[['ram',80,4]]]]];raw=b'\xe8'+(-25).to_bytes(4,'little',signed=True)
    require(direct(cell,raw)==80 and typed(good,b'\x04\x08')==[(0,'LOAD',4),(1,'STORE',8)],'control positive')
    dis=Spans([(9,12),(12,17),(20,22)]);require(dis.overlaps(8,10) and not dis.overlaps(17,20) and cut(9,30,[9,17,22])==17,'interval control');coverage(9,17,[(9,12),(12,17)])
    rejected=[]
    def reject(key,f):
        try: f()
        except ValueError:rejected.append(key);return
        raise ValueError('synthetic control accepted: '+key)
    reject('unsigned-or-wrong-displacement',lambda:direct(cell,raw[:1]+b'\x19\0\0\0'))
    reject('width4-RAM-vs-register',lambda:direct([100,5,'CALL',[['CALL',None,[['register',80,4]]]]],raw))
    reject('lost-selector',lambda:typed(good,b'\x04'))
    reject('zero-selector-width',lambda:typed(good,b'\x04\0'))
    reject('selector-swap-seal',lambda:sealed(b'\x08\x04',digest(b'\x04\x08'),'synthetic ordered tape'))
    reject('ordinary-operand-used-as-selector',lambda:typed([['LOAD',['unique',1,3],[['ram',0,4],['register',1,4]]]],b'\x04'))
    reject('space-in-value-position',lambda:typed([['COPY',['unique',1,3],[['space','ram',0]]]],b''))
    reject('const-output',lambda:typed([['COPY',['const',11,1],[['register',1,1]]]],b''))
    reject('bool-offset',lambda:typed([['COPY',['register',True,4],[]]],b''))
    reject('row-hole',lambda:coverage(9,17,[(9,12),(13,17)]))
    reject('row-overlap',lambda:coverage(9,17,[(9,13),(12,17)]))
    reject('adjacent-body-annexed',lambda:coverage(9,17,[(9,12),(12,22)]))
    reject('adjacent-body-swallowed-by-ceiling',lambda:require(cut(9,30,[9,17,22])==22,'next entry ceiling'))
    reject('hidden-site-starts-before-body',lambda:require(not dis.overlaps(7,10),'crossing left boundary'))
    return rejected

def run(a):
    root=a.root; baseline=root/a.baseline; parent=baseline.parent; w43=root/'runs/sho-detached-methods-913311e'; w44=(root/a.roster).parent
    require((a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha,a.roster_sha)==(S,C,I,R),'unexpected caller pins')
    image=Image(pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMG));ix=obj(pin(parent/'INDEX.json',I));catalog=obj(pin(baseline/'generated.json',C))
    require(ix['integrity']['generated/generated.json']==C and ix['input_sha256']==catalog['inputs']['client']==IMG and ix['live_clearance'] is False and ix['observed_gameplay'] is False,'wrong predecessor or authority')
    require(catalog['files']['sites.tsv']==S and catalog['files']['gaps.tsv']==G and catalog['inputs']['functions']==O,'predecessor catalog chain')
    bodies=roster(pin(root/a.roster,R));parent_bodies=roster(pin(w43/'inspection.tsv',R43));parent_m=obj(pin(w43/'sources/manifest.json',P43));require(parent_m['roster']==R43 and parent_m['trial']==P42 and parent_m['predecessor_index']==I and parent_m['runtime_authority'] is False and parent_m['linked'] is False,'parent manifest')
    parent_files={s:pin(w43/'sources'/s,parent_m['files'][s]) for s in ('locations.tsv','sites.tsv','review.cpp')};p_lines=parent_files['review.cpp'].splitlines();p_loc={hx(x['pc']):x for x in table(parent_files['locations.tsv'])};p_sites={hx(x['va']):x for x in table(parent_files['sites.tsv'])}
    require(len(p_loc)==len(p_sites)==3318 and p_loc.keys()==p_sites.keys(),'parent site/location coverage')
    seeds={};layers={};collected={};pc_order={};rbytes={};selector_tape={};typed_tape={};union_lines={};summary={};edges=defaultdict(list);ledger=[];nodes=Counter();widths_total=Counter();ops_total=Counter();memory_total=Counter();mnemonics=Counter();counts=Counter()
    for folder,(name,seed_pin,idx_pin,tape_pin) in PINS.items():
        group=seed_rows(pin(w44/name,seed_pin));idx=obj(pin(w44/folder/'index.json',idx_pin));tape=pin(w44/folder/'packets.jsonl',tape_pin)
        require(idx['image']==IMG and idx['packets']==tape_pin and idx['seeds']==seed_pin and idx['gaps']==G and idx['held']=={} and idx['authorized'] is False and idx['rollback_verified'] is True,'trial provenance')
        require(set(idx['bodies'])==set(map(hex,group)) and not seeds.keys()&group.keys(),'trial entry partition');seeds.update(group)
        prev=0;cnt=0
        for line in tape.splitlines(keepends=True):
            e,row,sel,raw,mem=packet(line,image);pc,n,m,ops=row;require(e in group and pc>=prev and pc not in pc_order and e<=pc<pc+n<=group[e][0],'repeated/overlapping/out of ceiling');prev=pc+n;cnt+=1;layers[e]=folder;pc_order[pc]=e
            collected.setdefault(e,[]).append((pc,pc+n));rbytes.setdefault(e,bytearray()).extend(raw);selector_tape.setdefault(e,bytearray()).extend(sel);typed_tape.setdefault(e,sha256()).update(compact(row)+b'\n');summary.setdefault(e,Counter()).update(rows=1,ops=len(ops),selectors=len(sel),bytes=n);mnemonics[m]+=1
            for op,o,args in ops:
                ops_total[op]+=1
                for v in ([o] if o is not None else [])+args:nodes[v[0],v[2]]+=1
            for slot,tag,w in mem:memory_total[tag,w]+=1; widths_total[w]+=1
            fileoff=image.offset(pc,n)[0];ledger.append((e,pc,hex(e),hex(pc),hex(fileoff),n,raw.hex(),sel.hex(),len(ops),','.join(f'{slot}:{op}:{width}' for slot,op,width in mem),digest(compact(row))))
            require(line==compact([e,row,sel.hex(),raw.hex()])+b'\n','noncanonical signed tape line');union_lines[pc]=line
            dst=direct(row,raw)
            if dst is not None:edges[folder].append((e,pc,dst))
        require(cnt==idx['rows'],'trial row total');counts[folder+'_rows']=cnt
        for e in group:
            ib=idx['bodies'][hex(e)];require(ib['contained'] is True and ib['complete'] is True and len(ib['ranges'])==1 and ib['ranges'][0][0]==e and [tuple(x) for x in ib['ranges']]==bodies[e],'complete roster/index equality');coverage(e,bodies[e][0][1],collected[e]);require(bytes(rbytes[e])==image.bytes(e,len(rbytes[e]),'.text'),'contiguous original bytes')
    require(set(seeds)==set(bodies)==set(collected) and len(seeds)==27,'primary+secondary are precisely W44 roster')
    require(not set(seeds)&set(parent_bodies),'parent entry re-used');future=sorted(set(seeds)|set(parent_bodies));gaps={};cat_off=0;last_end=0;gap_list=[];ub=pin(baseline/'unlisted.bin',catalog['files']['unlisted.bin'])
    for t in table(pin(baseline/'gaps.tsv',G)):
        low,high,size=hx(t['start']),hx(t['end_exclusive']),int(t['bytes']);require(last_end<=low<high and size==high-low,'gap table order/size');gaps[low,high]=(cat_off,t['sha256']);gap_list.append((low,high));cat_off+=size;last_end=high
    require(cat_off==len(ub),'unlisted pack length');gap_starts=[s for s,t in gap_list];target_gaps=sorted(set((g,h) for l,g,h,cells in seeds.values()));parent_spans=Spans(span for spans in parent_bodies.values() for span in spans);body_rows=[]
    for e,(l,g,h,cells) in sorted(seeds.items()):
        require((g,h) in gaps and l==cut(e,h,future),'not exact W42 gap / nearest parent-or-helper ceiling');end=bodies[e][0][1];require(not parent_spans.overlaps(e,end),'W43 body overlap');off,seal=gaps[g,h];orig=image.bytes(g,h-g,'.text');require(seal==digest(orig) and ub[off:off+h-g]==orig,'original gap/catalog bytes mismatch');require(ub[off+e-g:off+end-g]==rbytes[e],'raw body / original unlisted packing mismatch');ss=summary[e]
        body_rows.append((layers[e],hex(e),hex(end),hex(l),hex(g),hex(h),e-g,l-end,ss['rows'],ss['bytes'],ss['ops'],ss['selectors'],digest(rbytes[e]),digest(selector_tape[e]),typed_tape[e].hexdigest(),','.join(map(hex,cells))))
    # Partition each entire W42 gap, not just the byte intervals beginning at the seed.
    # Even a non-CC byte in a remainder confers no code or data interpretation.
    partition=[];partition_bytes=Counter();partition_count=Counter();outside_byte_values=Counter()
    for g,h in target_gaps:
        protected=[(x,y,'W44',e) for e,rr in bodies.items() for x,y in rr if x<h and g<y]
        protected+=[(x,y,'W43',e) for e,rr in parent_bodies.items() for x,y in rr if x<h and g<y];blocks=[];last=g
        for x,y,tag,e in sorted(protected):
            require(last<=x<y<=h,'overlapping body or component outside gap')
            if last<x:blocks.append((last,x,'outside',None))
            blocks.append((x,y,tag,e));last=y
        if last<h:blocks.append((last,h,'outside',None))
        coverage(g,h,[(x,y) for x,y,tag,e in blocks]);packed_offset,gap_sha=gaps[g,h]
        for x,y,tag,e in blocks:
            raw=image.bytes(x,y-x,'.text');off=packed_offset+x-g;require(ub[off:off+len(raw)]==raw,'component packed/raw mismatch');partition_bytes[tag]+=y-x;partition_count[tag]+=1
            if tag=='outside':outside_byte_values.update(raw)
            partition.append((hex(g),hex(h),hex(x),hex(y),tag,'' if e is None else hex(e),y-x,hex(off),digest(raw),raw.hex() if tag=='outside' else ''))
    owners={};exclude=Spans(target_gaps+[r for spans in parent_bodies.values() for r in spans]);owner_n=0
    for t in table(pin(parent/'export/functions.tsv',O)):
        e=hx(t['entry_va']);owners[e]=t
        for lo,hi in ranges(t['inclusive_ranges']):require(not exclude.overlaps(lo,hi),'W42 owner intersects a checked interval');owner_n+=1
    w42_site_n=0;sites_hash=sha256();last_end=0
    with (baseline/'sites.tsv').open('rb') as f:
        header=f.readline();sites_hash.update(header);require(header.startswith(b'va\tsize\t'),'predecessor site header')
        for line in f:
            sites_hash.update(line);lo,sz,_=line.split(b'\t',2);lo=hx(lo);hi=lo+int(sz);require(last_end<=lo<hi and not exclude.overlaps(lo,hi),'W42 issued site overlaps or is unsorted');last_end=hi;w42_site_n+=1
    require(sites_hash.hexdigest()==S,'predecessor site seal')
    all_old=defaultdict(list); old_seed=seed_rows(pin(parent/'seeds.tsv',A42));primary={};p_seen=set();old_trial=pin(parent/'trial/packets.jsonl',P42);original_cells=set();parent_direct=Counter()
    for e,(_,_,_,cells) in old_seed.items():
        for cell in cells:
            require(cell not in original_cells and image.bytes(cell,4)==e.to_bytes(4,'little'),'changed or repeated original W42 pointer');original_cells.add(cell)
    for line in old_trial.splitlines():
        e,row,_,_=obj(line);pc=row[0]
        if e not in parent_bodies:continue
        e,row,sel,raw,mem=packet(line,image);s=p_sites[pc];loc=p_loc[pc];require(pc not in p_seen and hx(loc['entry'])==e and s['owner']=='' and int(s['size'])==row[1] and s['mnemonic']==row[2] and int(s['ops'])==len(row[3]),'signed W43/W42 row mismatch');p_seen.add(pc)
        dst=direct(row,raw)
        if dst is None:continue
        parent_direct['owned' if dst in owners else 'unowned']+=1
        if dst in owners:continue
        require(s['kind']=='stop' and s['reason']=='call-unresolved-entry' and hx(s['target'])==dst,'unowned E8 does not have exact W43 stop');idx=int(loc['line'])-1
        require(p_lines[idx]==f'case {hex(pc)}:'.encode('ascii') and p_lines[idx+2]==f'return stop({hex(pc)},"CALL","call-unresolved-entry"); // '.encode('ascii')+compact(row[3]),'W43 physical case not identical to signed CALL operands');all_old[dst].append((e,pc,dst));primary[pc]=(e,dst,sel,raw,int(loc['line']))
    require(p_seen==set(p_loc),'not all W43 cases present in original trial');unresolved={pc for pc,t in p_sites.items() if t['reason']=='call-unresolved-entry'};require(unresolved==primary.keys(),'uncounted unresolved W43 stop')
    groups={folder:{e:set(v[3]) for e,v in seeds.items() if layers[e]==folder} for folder in PINS};require(groups['trial']=={e:{pc for _,pc,_ in rows} for e,rows in all_old.items()},'all primary seed PCs and destinations from W43')
    secondary=defaultdict(set)
    for e,pc,dst in edges['trial']:
        if dst not in owners:secondary[dst].add(pc)
    require(dict(secondary)==groups['second']=={0x52c930:{0x52d1e2}},'all secondary origins and destinations');require(edges['second']==[(0x52c930,0x52c974,0x52bf80)] and 0x52bf80 in owners and owners[0x52bf80]['thunk']=='0','secondary terminal successor')
    # Check unlisted-byte and original-pointer provenance independently for every seed occurrence.
    def gap_bytes(pc,n):
        i=bisect_right(gap_starts,pc)-1;require(i>=0,'no containing W42 gap');g,h=gap_list[i];require(g<=pc<pc+n<=h,'cell not wholly unlisted');off,_=gaps[g,h];require(im:=ub[off+pc-g:off+pc-g+n],'missing unlisted bytes');require(im==image.bytes(pc,n,'.text'),'unlisted cell bytes differ');return g,h
    for e,pc,dst in (item for rows in all_old.values() for item in rows):gap_bytes(pc,5)
    gap_bytes(0x52d1e2,5);labels=defaultdict(list)
    for t in table(pin(root/'runs/sho-source-labels-913311e/labels.tsv',LABEL)):labels[hx(t['target'])].append(t)
    aliases=[];alias_heads=('layer','caller','call_pc','callee','call_raw','call_selectors','W43_case_line','W39_source','W39_line','scope','name','role','label_target','witness','W42_method_cell')
    for pc,(e,dst,sel,raw,ln) in sorted(primary.items()):
        require(labels[e] and {hx(t['witness'])+4 for t in labels[e]}==set(old_seed[e][3]),'incomplete label or method-pointer alias set')
        for t in labels[e]:
            witness=hx(t['witness']);cell=witness+4;require(image.bytes(cell,4)==e.to_bytes(4,'little'),'original W42 method cell');aliases.append((43,hex(e),hex(pc),hex(dst),raw.hex(),sel.hex(),ln,t['source'],t['line'],t['scope'],t['name'],t['role'],t['target'],t['witness'],hex(cell)))
    orig=sorted([(43,e,pc,dst) for pc,(e,dst,sel,raw,ln) in primary.items()]+[(44,e,pc,dst) for e,pc,dst in edges['trial'] if dst in secondary],key=lambda x:(x[0],x[2]));orig_table=tsv(('layer','entry','pc','target'),[(w,hex(e),hex(pc),hex(d)) for w,e,pc,d in orig]);require(len(orig)==46,'inter-corpus origins')
    geom=tsv(('trial','entry','body_end','seed_limit','gap_start','gap_end','entry_minus_gap_start','limit_minus_body_end','rows','bytes','ops','selectors','original_body_sha256','ordered_selector_sha256','canonical_typed_lines_sha256','origin_pcs'),body_rows)
    body_ledger=tsv(('entry','pc','PE_file_offset','size','original_hex','selector_hex','ops','selector_op_index_kind_width','typed_line_sha256_no_LF'),[r[2:] for r in sorted(ledger)])
    partition_tsv=tsv(('gap','gap_end','start','end','corpus','entry','bytes','unlisted_file_offset','sha256','outside_original_hex'),partition)
    artifacts={'components.tsv':geom,'records.tsv':body_ledger,'origins.tsv':orig_table,'aliases.tsv':tsv(alias_heads,aliases),'partition.tsv':partition_tsv}
    if a.post:
        post=root/a.post;manifest=obj(pin(post/'manifest.json',M44));require(manifest['scope']=='detached-helpers-only' and manifest['runtime_authority'] is manifest['linked'] is False and manifest['predecessor_index']==I and manifest['roster']==R and manifest['parent_manifest']==P43 and manifest['trial']==PINS['trial'][3] and manifest['second']==PINS['second'][3] and manifest['owners']==O and manifest['rows']==1440 and manifest['entries']==27 and manifest['schema']==1,'post manifest anchors');files={n:pin(post/n,manifest['files'][n]) for n in ('review.cpp','origins.tsv','sites.tsv','locations.tsv')};require(files['origins.tsv']==orig_table,'post origins mismatch');cpp=files['review.cpp'].splitlines();loc=table(files['locations.tsv']);sites=table(files['sites.tsv']);require(len(loc)==len(sites)==len(ledger),'post case count')
        for old,new,site in zip(sorted(ledger),loc,sites,strict=True):
            e,pc=old[:2];require((new['entry'],new['end'],new['pc'])==(hex(e),hex(bodies[e][0][1]),hex(pc)) and site['va']==hex(pc) and site['owner']=='' and int(site['size'])==old[5] and int(site['ops'])==old[8] and cpp[int(new['line'])-1]==f'case {hex(pc)}:'.encode('ascii'),'post case/row mismatch')
    report={'trials':dict(counts),'entries':len(seeds),'distinct_W42_gap_components':len(target_gaps),'rows':len(ledger),'bytes':sum(map(len,rbytes.values())),'ops':sum(ops_total.values()),'selectors':sum(widths_total.values()),'selector_widths':dict(sorted(widths_total.items())),'memory_selectors':{f'{op}:{width}':n for (op,width),n in sorted(memory_total.items())},'typed_node_classes':{f'{tag}:{w}':n for (tag,w),n in sorted(nodes.items())},'operation_occurrences':dict(sorted(ops_total.items())),'mnemonic_occurrences':dict(sorted(mnemonics.items())),'producer_aliases':len(aliases),'W43_parents':len({v[0] for v in primary.values()}),'origins_per_layer':dict(Counter(w for w,e,p,d in orig)),'nested_direct_per_trial':{k:len(v) for k,v in edges.items()},'W42_owners_scanned':len(owners),'W42_owner_fragments_scanned':owner_n,'W42_sites_scanned':w42_site_n,'all_W42_gaps_scanned':len(gaps),'ordered_selector_stream_sha256':digest(b''.join(selector_tape[k] for k in sorted(seeds))),'original_body_union_sha256':digest(b''.join(rbytes[k] for k in sorted(seeds))),'controls_rejected':controls(),'evidence_sha256':{k:digest(v) for k,v in artifacts.items()},'post':bool(a.post),'runtime_authority':False}
    union_hash=sha256()
    for pc in sorted(union_lines):union_hash.update(union_lines[pc])
    report.update(typed_packet_union_sha256=union_hash.hexdigest(),component_partition_bytes=dict(partition_bytes),component_partition_spans=dict(partition_count),outside_literal_bytes={f'{k:02x}':v for k,v in sorted(outside_byte_values.items())},W43_direct=dict(parent_direct),original_W42_seed_targets=len(old_seed),original_W42_pointer_cells=len(original_cells))
    require(len(original_cells)==127 and len(old_seed)==125 and parent_direct=={'owned':250,'unowned':45},'paired original pointer or direct contact counts')
    require((report['entries'],report['rows'],report['bytes'],report['ops'],report['selectors'])==(27,1440,4186,7025,932),'unexpected W44 union cardinalities');text=(json.dumps(report,indent=2,sort_keys=True)+'\n').encode('ascii')
    if a.evidence:
        for n,v in dict(artifacts,**{'summary.json':text}).items():
            p=a.evidence/n
            if not p.is_file() or p.read_bytes()!=v:p.write_bytes(v)
    print(text.decode('ascii'),end='')

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--root',type=Path,default=Path('.'));ap.add_argument('--baseline',type=Path,default=Path('runs/sho-gap-methods-913311e/generated'));ap.add_argument('--baseline-sha',default=S);ap.add_argument('--baseline-catalog-sha',default=C);ap.add_argument('--baseline-index-sha',default=I);ap.add_argument('--roster',type=Path,default=Path('runs/sho-motion-helpers-913311e/inspection.tsv'));ap.add_argument('--roster-sha',default=R);ap.add_argument('--post',type=Path);ap.add_argument('--evidence',type=Path,help='existing output directory for exact LF evidence tables');run(ap.parse_args())
