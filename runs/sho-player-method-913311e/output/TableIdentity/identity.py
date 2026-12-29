"""W41 read-only record assay. No guest code, project imports, decoder or expression evaluator."""
import argparse
from bisect import bisect_right
import collections
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

IMG = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
IR = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
W22OWN = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
W38 = ('8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26', '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64', '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5')
W40S = 'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d'
W40C = '096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66'
W40I = '83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356'
W40O = 'fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954'
ALIAS = '4b329327bfe86a629b905a6755a79582e5ea5757d580ff1e40ee66dc7a6aaa9e'
ALIAS_FILE = Path('C:/Users/z/AppData/Local/Temp/sho-backward-methods-913311e/output/NameOrigins/aliases.tsv')
HEADER = b'entry\tname\tregistration\tslot\tdestination\tranges\n'
PLAYER = b'0x43d430\tplayer\t0x88f750\t0x8a4ee8\t0x43d3b0\t0043d3b0-0043d438\n'
SITEHEAD = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
FOCAL = {0x994348: 0x43d3c9, 0x99434c: 0x43d3f9, 0x994350: 0x43d429, 0x9956a8: 0x44fe40, 0x9956ac: 0x44fe6b}

def check(ok, reason):
    if not ok:
        raise ValueError(reason)

def sha(x): return hashlib.sha256(x).hexdigest()
def pin(p, h):
    check(isinstance(h,str) and re.fullmatch(r'[a-f0-9]{64}',h), 'missing SHA-256: '+str(p))
    b = p.read_bytes(); check(sha(b)==h,'digest: '+str(p)); return b

def u32(b, off=0): return struct.unpack_from('<I', b, off)[0]
def pack(n): return struct.pack('<I', n)
def csvtab(b): return csv.DictReader(io.StringIO(b.decode('ascii')), delimiter='\t')
def fullhits(b, key):
    a=[]; pos=0
    while (hit:=b.find(key,pos))>=0:
        a.append(hit); pos=hit+1
    return a

def approval(b):
    check(b in (HEADER,HEADER+PLAYER),'approval must be zero rows or the one exact canonical player row'); return b!=HEADER

class PE:
    def __init__(self,b):
        self.b=b; check(b[:2]==b'MZ','DOS magic'); pe=u32(b,60); check(b[pe:pe+4]==b'PE\0\0','PE signature')
        machine,n=struct.unpack_from('<HH',b,pe+4); opt=pe+24; opts=struct.unpack_from('<H',b,pe+20)[0]; check(machine==0x14c and opts>=224 and b[opt:opt+2]==b'\x0b\x01','PE32')
        self.base=u32(b,opt+28); self.hdr=u32(b,opt+60); check(u32(b,opt+92)>=11,'directory count')
        self.dd=[struct.unpack_from('<II',b,opt+96+8*j) for j in range(11)]; self.sec={}
        for j in range(n):
            p=opt+opts+40*j; name=b[p:p+8].rstrip(b'\0').decode('ascii'); vs,rv,sz,off=struct.unpack_from('<IIII',b,p+8)
            check(name not in self.sec and 0<off and off+sz<=len(b),'section bounds'); self.sec[name]=(self.base+rv, min(vs,sz), off, sz)
    def off(self, va, n=1):
        hits=[p+va-a for a,s,p,_ in self.sec.values() if a<=va and va+n<=a+s]; check(n>0 and len(hits)==1,'not one initialized file span: '+hex(va)); return hits[0]
    def va(self, off, n=1):
        hits=[a+off-p for a,s,p,_ in self.sec.values() if p<=off and off+n<=p+s]; return hits[0] if len(hits)==1 else None
    def data(self, va, n):
        p=self.off(va,n); return self.b[p:p+n]
    def word(self, va): return u32(self.b,self.off(va,4))
    def within(self,name,va,n):
        a,s,_,_=self.sec[name]; return a<=va and va+n<=a+s

# Partition a complete independent initialized span into maximal strictly ascending,
# aligned runs of values in the text-RVA domain. No pointer/count or labels as inputs.
def aligned_runs(words, low, high, anchor_ids):
    runs=[]; start=0; prev=None
    for idx,value in enumerate(words):
        good=low<=value<high
        if prev is not None and (not good or value<=prev):
            if start<=min(anchor_ids) and max(anchor_ids)<idx: runs.append((start,idx))
            prev=None
        if good:
            if prev is None: start=idx
            prev=value
    if prev is not None and start<=min(anchor_ids) and max(anchor_ids)<len(words): runs.append((start,len(words)))
    check(len(runs)==1,'five recorded cells not in one maximal strictly increasing text-RVA run'); return runs[0]

def corroborate_extension(pointer, count, loc, dirs, internal, lo, hi):
    (d,ds),(tls,ts)=dirs
    check(ds==64 and internal==72 and tls==d+internal and ts==24,'directory and separate TLS boundaries')
    check(loc==d+ds and loc+8==tls and pointer==lo and lo+4*count==hi,'separate pair mismatches independently delimited extent')

def table(p):
    rd,n,off,_=p.sec['.rdata']; text,tn,_,_=p.sec['.text']; ids=[(s-rd)//4 for s in FOCAL]; check(all(s>=rd and (s-rd)%4==0 for s in FOCAL),'unaligned collision cell')
    words=memoryview(p.b)[off:off+n//4*4].cast('I'); check(sys.byteorder=='little','LE32 evidence host required')
    i,j=aligned_runs(words,text-p.base,text+tn-p.base,ids); lo=rd+4*i; hi=rd+4*j; vals=list(words[i:j]); ptr_count=pack(lo)+pack(j-i)
    hits=fullhits(p.b,ptr_count);check(len(hits)==1,'independent pointer/count pair not unique in full file'); ext=p.va(hits[0],8); check(ext is not None and p.within('.rdata',ext,8),'separate pair backing'); tls_r,ts=p.dd[9]; d_r,ds=p.dd[10]; d=p.base+d_r; tls=p.base+tls_r
    published=p.data(d,ds); internal=u32(published); ptr,cnt=struct.unpack('<II',p.data(ext,8))
    corroborate_extension(ptr,cnt,ext,((d,ds),(tls,ts)),internal,lo,hi)
    check((len(vals),p.word(lo-4),p.word(hi))==(6870,0,0),'full run cardinality/delimiters')
    check({s:p.word(s) for s in FOCAL}==FOCAL,'W40 slot value changed')
    return lo,hi,vals,{'reported_directory':[d,d+ds], 'declared_internal_size':internal,'separate_file_interval':[ext,ext+8], 'separate_file_offset':hits[0], 'next_TLS_directory':[tls,tls+ts], 'table_section':'.rdata','table_half_open':[lo,hi], 'file_half_open':[p.off(lo,hi-lo),p.off(lo,hi-lo)+hi-lo],'adjacent_dwords':[p.word(lo-4),p.word(hi)],'table_le32_sha256':sha(p.data(lo,hi-lo)), 'raw_pair_sha256':sha(ptr_count), 'published_directory_sha256':sha(published),'loader_consumption':'NOT ESTABLISHED'}

def bpin(base,args):
    hashes=(args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha)
    known38=base.parent.name=='sho-string-sentinels-913311e'; known40=base.parent.name=='sho-backward-methods-913311e'
    check(base.name=='generated' and ((known38 and hashes==W38) or (known40 and hashes==(W40S,W40C,W40I))),'unknown baseline or wrong external pins')
    idx=json.loads(pin(base.parent/'INDEX.json',hashes[2])); cat=json.loads(pin(base/'generated.json',hashes[1]));
    check(idx['input_sha256']==IMG and idx['integrity']['generated/sites.tsv']==hashes[0] and idx['integrity']['generated/generated.json']==hashes[1],'INDEX to catalog/ledger tuple')
    check(cat['inputs']['client']==IMG and cat['inputs']['functions']==(W22OWN if known38 else W40O) and cat['inputs']['listing']==IR and cat['files']['sites.tsv']==hashes[0],'baseline lineage or contents')
    return pin(base/'sites.tsv',hashes[0]),cat

def raw_refs(p, watched, lo, hi):
    refs=collections.defaultdict(list)
    for off in range(len(p.b)-3):
        v=u32(p.b,off)
        if v in watched or lo<=v<hi: refs[v].append(off)
    return refs

def slots(ops):
    for i,(op,out,ins) in enumerate(ops):
        if out is not None: yield i,op,'out',out
        for j,x in enumerate(ins): yield i,op,'in'+str(j),x

def tagged_records(p):
    # Reverse direction: physical tag search over EVERY byte of the file, not
    # records enumerated by the table or found by looking beside an instruction.
    tags={}
    for off in fullhits(p.b,pack(0x19930522)):
        d=p.va(off,36); check(d is not None and not d%4 and p.within('.rdata',d,36),'unbacked or unaligned independent descriptor tag')
        fields=struct.unpack('<9I',p.data(d,36)); n,sub=fields[1:3]
        check(n>0 and p.within('.rdata',sub,8*n),'descriptor counted row span')
        tags[d]=(n,sub,sha(p.data(d,36)))
    return tags

def bijection(expected, observed):
    check(len(observed)==len(set(observed)) and set(observed)==set(expected),'descriptor/tag bijection')

def listed_info(p, rawir, req, lo, hi, targets, collect, tags):
    typed=collections.defaultdict(list); local={}; dest_seen=set(); keep=set(collect); q=0
    runs={}; cur=None; shape=[]; descriptors=[]; end=0; dig=None
    cells=sorted((s-d,s+4-d,'VA' if not d else 'lower-numeral',s) for s in FOCAL for d in (0,p.base)); ends=[x[1] for x in cells];spans=[];max_ram_width=0
    def record_span(a,w,pc,i,op,coord,role):
        j=bisect_right(ends,a)
        while j<len(cells) and cells[j][0]<a+w:
            if a<cells[j][1]: spans.append([*cells[j],pc,i,op,coord,a,w,role])
            j+=1
    with gzip.GzipFile(fileobj=io.BytesIO(rawir)) as f:
        for line in f:
            q+=1; va,n,m,ops=json.loads(line)
            if va in targets:
                check(cur is None,'overlapping resolved record runs'); dest_seen.add(va); cur=va; end=va; shape=[];descriptors=[];dig=hashlib.sha256()
            if cur is not None:
                check(end==va and len(shape)<32,'noncontiguous or unbounded record signature');end=va+n;shape.append(m);dig.update(line)
                if n==5 and m=='MOV' and p.data(va,1)==b'\xb8':
                    d=p.word(va+1)
                    if d in tags:
                        check(ops==[['COPY',['register',0,4],[['const',d,4]]]],'descriptor immediate role'); descriptors.append((va,d))
                if m in ('RET','JMP'):
                    if descriptors:
                        check(len(descriptors)==1 and descriptors[0][0]+5==va and ops==[['BRANCH',None,[['ram',0x694b9e,4]]]],'separate terminal label next to typed descriptor')
                    else:
                        check(shape==['PUSH']*6+['CALL','ADD','RET'],'unrecognized untagged record signature')
                    runs[cur]=(va+n,descriptors[0] if descriptors else None,tuple(shape),dig.hexdigest());cur=None
            if va in keep: local[va]=(n,m,ops,sha(line))
            for i,op,field,x in slots(ops):
                space,v,width=x
                if type(v) is int and (v in req or lo<=v<hi): typed[v].append([va,i,op,field,space,width])
                if space=='ram' and type(v) is int:
                    max_ram_width=max(max_ram_width,width);role='direct-label-not-storage' if field=='in0' and op in ('BRANCH','CBRANCH','CALL') else 'RAM-record'
                    record_span(v,width,va,i,op,field,role)
                if space=='const' and type(v) is int and field=='in1' and op in ('LOAD','STORE'):
                    data_width=ops[i][1][2] if op=='LOAD' else ops[i][2][2][2]
                    record_span(v,data_width,va,i,op,field,'literal-address-'+op)
    check(q==1422697 and dest_seen==targets and set(runs)==targets and cur is None,'W22 missing resolved record or partial scan')
    bijection(tags,[r[1][1] for r in runs.values() if r[1]]); check(len(tags)==len(targets)-1,'tagged and exceptional families')
    check(all(r[2]=='lower-numeral' and r[-1]=='direct-label-not-storage' for r in spans),'unexplained actual or hypothetical focal storage-width overlap')
    return q,typed,local,runs,{'max_W22_RAM_width':max_ram_width,'rows':spans,'schema':['domain_start','domain_end','domain','original_storage_va','pc','op_index','op','coordinate','start_number','width','comparison_role']}

def ledger_scan(raw, protected, targets):
    it=io.BytesIO(raw); check(it.readline()==SITEHEAD,'site ledger header'); rows={}; n=0; unowned=set(); prev=0
    for line in it:
        a,sz,ops,o,m,k,t,r=line.rstrip(b'\n').split(b'\t'); va=int(a,16);size=int(sz);check(prev<=va and size>0,'ledger overlap, order or width');prev=va+size;n+=1
        if va in targets:
            if not o: unowned.add(va)
        if va in protected or va in targets:
            check(va not in rows,'duplicate site'); rows[va]=(int(sz),o.decode(),m.decode(),k.decode(),t.decode(),r.decode())
    check(n==1422697 and unowned==targets,'missing, newly owned or duplicate resolved target'); return rows

def owner_ranges(records):
    result=[]
    for r in records:
        for part in r['inclusive_ranges'].split(';'):
            a,b=map(lambda x:int(x,16),part.split('-'));check(a<=b,'owner range');result.append((a,b,r['entry_va']))
    return sorted(result)

def check_no_handler_owner(parts,runs):
    i=0
    for t in sorted(runs):
        while i<len(parts) and parts[i][1]<t: i+=1
        check(i==len(parts) or parts[i][0]>=runs[t][0],'handler bytes assigned to owner at '+hex(t))

def focal_verdict(rawoff,typed,expected_field, expect_site):
    check(rawoff==[expected_field],'unexpected full-file resolved-target reference')
    check(typed==[[expect_site,0,'COPY','in0','const',4]],'unexpected resolved-target typed role, extra reference or missing copy')

def canon_aliases(p):
    b=pin(ALIAS_FILE,ALIAS); kept=[]
    for row in csvtab(b):
        if row['entry'] not in ('0x43d430','0x44ff10'): continue
        s=int(row['source_va'],16); v=int(row['value'],16); off=int(row['file_offset'],16)
        check(p.off(s,4)==off and u32(p.b,off)==v,'historical byte mismatch'); kept.append(row)
    check(len(kept)==8 and {int(r['source_va'],16):int(r['value'],16) for r in kept if r['section']=='.rdata'}==FOCAL,'prior complete observations'); return kept

def getargs(peer=False):
    a=argparse.ArgumentParser(description=__doc__)
    for opt in ('root','baseline','baseline-sha','baseline-catalog-sha','baseline-index-sha','approved','approved-sha'):
        a.add_argument('--'+opt,required=True)
    for opt in ('post','owners','owners-sha'): a.add_argument('--'+opt)
    if peer:
        a.add_argument('--peer-json');a.add_argument('--peer-sha')
    return a.parse_args()

def prove(args):
    root=Path(args.root).resolve(); base=(root/args.baseline).resolve(); check(base.parent.parent==root/'runs','baseline location'); sites,cat=bpin(base,args); selected=approval(pin(root/args.approved,args.approved_sha)); p=PE(pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMG)); kept=canon_aliases(p)
    exp=root/'runs/sho-script-owners-913311e/export'; ir=pin(exp/'indexed/sho.text.jsonl.gz',IR); lo,hi,vals,bounds=table(p); tgts={v+p.base for v in vals}; check(len(tgts)==len(vals),'RVA distinctness')
    focus={s:p.base+v for s,v in FOCAL.items()}; tags=tagged_records(p); req=set(tgts)|set(tags)|set(FOCAL.values())|set(range(bounds['reported_directory'][0],bounds['next_TLS_directory'][0])); req.update(v+i for v in focus.values() for i in range(27))
    hypothetical={v-p.base+i for v in FOCAL for i in range(4)}|{v-p.base for v in FOCAL.values()}; req.update(hypothetical);req.update(range(lo-p.base,hi-p.base));raw=raw_refs(p,req,lo,hi)
    # Only potential immediate-field addresses; no decoding, no claiming a byte match as listed.
    pr={p.va(o,4)-1 for t in tgts for o in raw[t] if p.va(o,4) is not None}; near=set();
    for t in focus.values():
        for o in raw[t]:
            if (v:=p.va(o,4)) is not None: near.update(range(v-3,v+0x28))
        near.update(range(t,t+27))
    source_rows={p.va(o,4)+i for n in raw if lo<=n<hi for o in raw[n] if p.va(o,4) is not None for i in range(-14,4)}
    exceptions={p.va(off,4) for t in tgts if len(raw[t])!=1 for off in raw[t]}; exceptions|={p.va(off,4) for t in hypothetical for off in raw[t]}; extra_rows={va+i for va in exceptions if va is not None for i in range(-14,4)}
    interest=near|pr|source_rows|extra_rows|set(FOCAL.values()); n,typed,local,runs,ram_spans=listed_info(p,ir,req,lo,hi,tgts,interest,tags); interest.update(pc for t,(end,*_) in runs.items() for pc in range(t,end)); rows=ledger_scan(sites,interest,tgts)
    parts=owner_ranges(csvtab(pin(exp/'functions.tsv',W22OWN)));check_no_handler_owner(parts,runs)
    if base.parent.name=='sho-backward-methods-913311e':
        w40parts=owner_ranges(csvtab(pin(base.parent/'export/functions.tsv',W40O)));check_no_handler_owner(w40parts,runs)
        check(not any(a<=pc<=b for a,b,_ in w40parts for pc in (0x43d430,0x44ff10)), 'W40 candidate/control baseline ownership changed')
    owners_at=lambda va:[o for a,b,o in parts if a<=va<=b]
    full=[]; problems=[]; shapes=collections.Counter(); rawcounts=collections.Counter(); typedcounts=collections.Counter(); pcnt=collections.Counter(); psh={};
    for ix,v in enumerate(vals):
        t=p.base+v;s=lo+4*ix; check(rows[t][1]=='','resolved owner'); pushes=[]
        for ref in typed[t]:
            a,i,op,f,space,w=ref
            if (i,op,f,space,w)==(0,'COPY','in0','const',4) and a in local and local[a][:2]==(5,'PUSH') and p.data(a,5)==b'\x68'+pack(t): pushes.append(a)
        end,ds,shape,digest=runs[t]; desc=None
        if ds:
            pc,d=ds; check([pc,0,'COPY','in0','const',4] in typed[d],'independent tag backreference absent'); desc=[pc,d,*tags[d],raw[d],typed[d]]
        row=[ix,s,v,t,rows[t][2],raw[t],typed[t],pushes,[end,','.join(shape),digest,desc]]; full.append(row); psh[t]=pushes
        shapes[rows[t][2]]+=1; rawcounts[len(raw[t])]+=1; typedcounts[len(typed[t])]+=1; pcnt[len(pushes)]+=1
        if len(pushes)!=1 or len(typed[t])!=1 or len(raw[t])!=1: problems.append(ix)
    packet=[]
    for s,t in focus.items():
        ref=psh[t]; check(len(ref)==1,'focal raw/typed producer mismatch'); a=ref[0]; focal_verdict(raw[t],typed[t],p.off(a+1,4),a)
        check(all(not raw[x] and not typed[x] for x in range(s,s+4)),'unresolved direct reference into focal storage'); check(not owners_at(t) and owners_at(a)==[f'{a-2:08x}'],'focal historical owner')
        check(p.data(a-2,14)==b'\x6a\xff\x68'+pack(t)+b'\x64\xa1\0\0\0\0\x50','installer-family bytes')
        sig=[(a-2,2,'PUSH'),(a,5,'PUSH'),(a+5,6,'MOV'),(a+11,1,'PUSH')];
        check(all(local[x][:2]==(sz,m) and rows[x][:3]==(sz,hex(a-2),m) for x,sz,m in sig),'installer family signed rows'); check([x[0] for x in local[a+5][2]]==['INT_ADD','LOAD','COPY'] and local[a+5][2][0][2]==[['register',272,4],['const',0,4]],'listed segment-field row')
        st=[x for x in range(a+12,a+0x28) if x in local and p.data(x,6)==b'\x64\xa3\0\0\0\0' and local[x][:2]==(6,'MOV')]; check(len(st)==1 and [x[0] for x in local[st[0]][2]]==['INT_ADD','COPY','STORE'],'paired published segment-store row')
        seq=[(0,4,'MOV'),(4,3,'LEA'),(7,3,'MOV'),(10,2,'XOR'),(12,5,'CALL'),(17,5,'MOV'),(22,5,'JMP')]
        check(all(local[t+off][:2]==(sz,m) and rows[t+off][:3]==(sz,'',m) for off,sz,m in seq),'target row shape or orphan barrier')
        check(rows[t+12][3:]==('stop','0x694b8e','call-unowned-resume') and local[t+12][2][-1]==['CALL',None,[['ram',0x694b8e,4]]],'refused target CALL')
        check(rows[t+22][3:]==('branch','0x694b9e','') and local[t+22][2]==[['BRANCH',None,[['ram',0x694b9e,4]]]],'recorded branch literal')
        desc=p.word(t+18); check(p.data(t+17,1)==b'\xb8' and local[t+17][2]==[['COPY',['register',0,4],[['const',desc,4]]]],'descriptor literal'); check(p.within('.rdata',desc,36) and p.word(desc)==0x19930522,'separate data descriptor tag'); count=p.word(desc+4); sub=p.word(desc+8); check(0<count<0x1000 and p.within('.rdata',sub,count*8),'separate counted data span')
        # Preserve the adverse absolute-VA reading even for the coincident listed start.
        v=FOCAL[s]; check(raw[v]==[p.off(s,4)] and not typed[v], 'other raw or typed contact to recorded low numeral')
        packet.append({'slot':s,'ordinal':(s-lo)//4,'file':p.off(s,4),'stored_le32':p.data(s,4).hex(),'stored_number':v,'low_numeral_listed_start':v in local,'resolved_va':t,'raw_and_typed_inbound':[raw[t],typed[t]],'producer_owner':a-2,'installer_rows':[[x,local[x][0],local[x][1],p.data(x,local[x][0]).hex(),local[x][3]] for x in [a-2,a,a+5,a+11,st[0]]],'target_rows':[[t+off,sz,m,rows[t+off][3:],local[t+off][3]] for off,sz,m in seq],'descriptor_va':desc,'descriptor_u32':list(struct.unpack('<9I',p.data(desc,36))),'descriptor_counted_rows_hex':p.data(sub,count*8).hex(),'address_taken':True,'transfer_permission':False})
    def context(v,off):
        va=p.va(off,4); covering=[] if va is None else [[x,local[x][0],local[x][1],p.data(x,local[x][0]).hex(),local[x][3],[[op,src] for op,_,src in local[x][2] if op in ('CALL','BRANCH','CBRANCH')]] for x in range(va-14,va+4) if x in local and x+local[x][0]>va]
        return [v,off,va,covering]
    table_contacts=[context(v,off) for v in sorted(x for x in raw.keys()|typed.keys() if lo<=x<hi) for off in raw[v]]
    secondary=[context(t,off) for t in sorted(tgts) for off in raw[t] if p.va(off,4) not in {pc+1 for pc in psh[t]}]
    hypothetical_contacts={hex(v):{'raw':[context(v,off) for off in raw[v]],'typed':typed[v]} for v in sorted(hypothetical) if raw[v] or typed[v]}
    unknown={pc for v,off,pc,cover in table_contacts+secondary if not cover and pc is not None and p.within('.text',pc,4)};gap_points=unknown; gaps={}
    for g in csvtab(pin(base/'gaps.tsv',cat['files']['gaps.tsv'])):
        a,b=int(g['start'],16),int(g['end_exclusive'],16)
        for x in gap_points:
            if a<=x and x+4<=b:
                check(sha(p.data(a,b-a))==g['sha256'],'recorded gap bytes');gaps[hex(x)]=[a,b,g['sha256'],p.data(x,4).hex()]
    check(len(gaps)==len(gap_points),'missing unlisted source provenance')
    protected=sorted(set(rows)-set(FOCAL.values()));baseline_fingerprint=sha(b''.join((str((va,rows[va]))+'\n').encode('ascii') for va in protected));check(set(rows)&set(FOCAL.values())=={0x43d429} and rows[0x43d429]==(5,'','MOV','native','',''),'low numeral listed-start geometry')
    post_state=None; opts=(args.post,args.owners,args.owners_sha);check(all(opts) or not any(opts),'partial post tuple')
    if all(opts):
        check(base.parent.name=='sho-backward-methods-913311e','W38 is a preview, not the active physical predecessor')
        post=(root/args.post).resolve(); ownerpath=(root/args.owners).resolve(); identity_only=not selected and post==base and args.owners_sha==W40O
        check((identity_only or post==root/'runs/sho-player-method-913311e/generated') and ownerpath==post.parent/'export/functions.tsv','post identity')
        orows=list(csvtab(pin(ownerpath,args.owners_sha))); wanted='0043d3b0-0043d438' if selected else None; picked=[r for r in orows if int(r['entry_va'],16) in (0x43d430,0x44ff10)];check(len(picked)==int(selected) and (not picked or (int(picked[0]['entry_va'],16)==0x43d430 and picked[0]['inclusive_ranges']==wanted)),'post approved/held identity')
        check_no_handler_owner(owner_ranges(orows),runs)
        prows=ledger_scan((post/'sites.tsv').read_bytes(),interest,tgts);check(set(prows)==set(rows) and all(prows[x]==rows[x] for x in protected),'post handler/reference-row domain or field delta')
        check(prows[0x43d429]==(5,'0x43d430' if selected else '','MOV','native','',''),'post coincident listed-start disposition')
        post_state={'mode':'unchanged W40 identity control, NOT W41 post' if identity_only else 'scoped W41 protected-record comparison','protected_rows':len(protected),'baseline_fingerprint':baseline_fingerprint,'owners_sha256':args.owners_sha,'global_integrity':'out of scope; separate linked/whole-delta checks required'}
    rva_storage={'raw':[[off,p.va(off,4),v] for v in range(lo-p.base,hi-p.base) for off in raw[v]],'typed':[[v,*r] for v in range(lo-p.base,hi-p.base) for r in typed[v]]}
    return {'focal_storage_width_comparison':ram_spans,'hypothetical_entire_storage_RVA_numerals_not_pointers':rva_storage,'secondary_resolved_raw_windows':secondary,'hypothetical_storage_byte_RVA_or_low_number_minus_base':hypothetical_contacts,'hypothetical_numerals_examined':sorted(hypothetical),'unlisted_source_windows':gaps,'descriptor_family':{'independent_file_tag_count':len(tags),'distinct_linked_tag_count':len({ds[1] for _,ds,_,_ in runs.values() if ds}),'typed_run_classes':dict(collections.Counter(','.join(shape) for _,_,shape,_ in runs.values())),'record_tail_schema':['exclusive_end','mnemonic_sequence','W22_concatenated_line_sha256','descriptor_or_null_[COPY_pc,data_va,count,subtable,36_byte_sha,raw_file_offsets,typed_fields]']},'scope':'static data identity only; no handler, method, callback or transfer authorization','approved_selected':selected, 'inputs':{'image':IMG,'W22_listing':IR,'W22_owners':W22OWN,'W40_aliases':ALIAS,'baseline_sites':args.baseline_sha,'baseline_catalog':args.baseline_catalog_sha,'baseline_index':args.baseline_index_sha,'approved':args.approved_sha},'indices':'zero-based; integer VAs, except explicitly file/offset, ordinal and stored_number fields','PE':bounds,'original_pair_observations':kept,'focus':packet,'statistics':{'full_file_bytes':len(p.b),'unaligned_LE32_windows':len(p.b)-3,'typed_rows':n,'record_count':len(vals),'unowned_listed_starts':len(tgts),'start_mnemonics':shapes,'resolved_raw_counts':rawcounts,'resolved_typed_counts':typedcounts,'resolved_TYPED_PUSH_counts':pcnt,'non_singleton_indices_any_channel':problems},'table_contacts_schema':['value','source_file_offset','source_va','overlapping_listed_rows_pc_size_mnemonic_hex_sha_typed_control_fields'], 'table_raw_contacts':table_contacts, 'table_typed_contacts':{hex(k):typed[k] for k in sorted(typed) if lo<=k<hi and typed[k]},'extension_inbound':{hex(k):[raw[k],typed[k]] for k in sorted(req) if bounds['reported_directory'][0]<=k<bounds['next_TLS_directory'][0] and (raw[k] or typed[k])},'focus_span_numerals':{hex(k):[raw[k],typed[k]] for t in focus.values() for k in range(t,t+27) if raw[k] or typed[k]},'table_records_schema':['ordinal','storage_va','stored_RVA','resolved_VA','listed_first_mnemonic','all_absolute_raw_file_offsets','all_typed_equal_fields_[pc,op-index,op,field,space,width]','typed_PUSH_immediate_sites','record_tail'],'table_records':full,'evidence_limit':'static recorded numerals and listed fields, not dynamic references or loader/exception/return behavior','post':post_state}

if __name__=='__main__':
    try:
        json.dump(prove(getargs()),sys.stdout,sort_keys=True,separators=(',',':'));print()
    except (ValueError,KeyError,struct.error,OSError) as e:
        sys.exit('HOLD: '+str(e))
