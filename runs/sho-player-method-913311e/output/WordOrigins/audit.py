"""W41 frozen byte/record comparisons only. Never interprets guest instructions or IR.
Emits an origin ledger and an independently projected site digest. Not a runtime verifier.
All intervals in the evidence are half-open. The independent table/role packet is required.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

BASE = 0x400000
CLIENT = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LIST = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
W22OWN = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
W40OWN = 'fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954'
W38 = ('8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26','6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64','808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5')
W40SITE = 'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d'
W40CAT = '096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66'
W40INDEX = '83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356'
HEADER = b'entry\tname\tregistration\tslot\tdestination\tranges\n'
PLAYER = b'0x43d430\tplayer\t0x88f750\t0x8a4ee8\t0x43d3b0\t0043d3b0-0043d438\n'
# Each int tuple is an observation/check target, not an instruction decoder.
METHODS = [('player',0x43d3b0,0x43d430,0x43d439,0x88f750,0x8a4ee8,0x89d390,0xa55830,0x8abd94),('cancelCallback',0x44fe20,0x44ff10,0x44ff19,0x890070,0x8a5018,0x89d750,0xa56188,0x8accc4)]
CELLS = {0x687338:0x43d3e8,0x994348:0x43d3c9,0x99434c:0x43d3f9,0x994350:0x43d429,0x9956a8:0x44fe40,0x9956ac:0x44fe6b}
DIRECT = {'BRANCH','CBRANCH','CALL'}

def need(ok, s):
    if not ok: raise ValueError(s)

def sha(data): return hashlib.sha256(data).hexdigest()
def pinned(p,h):
    b=p.read_bytes(); need(re.fullmatch('[0-9a-f]{64}', h) and sha(b)==h,'digest mismatch: '+str(p)); return b

def selected(b):
    need(b in (HEADER,HEADER+PLAYER),'unexpected, duplicate, uncased or held proposal'); return b!=HEADER

def columns(b): return csv.DictReader(io.StringIO(b.decode('ascii')),delimiter='\t')
def hx(a): return None if a is None else hex(a)
def ui(b,p): return struct.unpack_from('<I',b,p)[0]

class Image:
    def __init__(self,b):
        self.b=b; p=ui(b,60); opt=p+24; n=struct.unpack_from('<H',b,p+6)[0]; q=opt+struct.unpack_from('<H',b,p+20)[0]
        need(b[:2]==b'MZ' and b[p:p+4]==b'PE\0\0' and struct.unpack_from('<H',b,opt)[0]==0x10b and ui(b,opt+28)==BASE,'pinned PE32 geometry'); self.sections=[('headers',0,ui(b,opt+60),BASE,ui(b,opt+60))]
        for i in range(n):
            h=q+40*i; virt,rva,size,off=struct.unpack_from('<4I',b,h+8);name=b[h:h+8].rstrip(b'\0').decode('ascii');self.sections.append((name,off,size,BASE+rva,virt))
        self.text=next(s for s in self.sections if s[0]=='.text');self.table=next(s for s in self.sections if s[0]=='.rdata')
    def section_at(self,o,n):
        matches=[(k,lo,va,virt) for k,lo,size,va,virt in self.sections if lo<=o and o+n<=lo+size];need(len(matches)<=1,'overlapping raw file');
        if not matches:return 'file-only',None
        k,lo,va,virt=matches[0];return (k if o+n<=lo+virt else k+'/raw-padding'),va+o-lo
    def offset(self,v,n):
        matches=[o+v-a for _,o,s,a,vs in self.sections if a<=v and v+n<=a+min(s,vs)];need(len(matches)==1,'no unique mapped bytes at '+hex(v));return matches[0]
    def get(self,v,n): o=self.offset(v,n);return self.b[o:o+n]
    def u(self,v):return ui(self.b,self.offset(v,4))
    def pad(self,a,z):
        lo=a;hi=z
        while self.get(lo-1,1)==b'\xcc':lo-=1
        while self.get(hi,1)==b'\xcc':hi+=1
        return lo,hi

def domains(img):
    spans=[]; words={}
    def add(n,a,z,rva=True):
        need(a<z and all(not(a<y and x<z) for _,x,y,_ in spans),'overlapping primary spans '+n);spans.append((n,a,z,rva))
        for k in range(a,z):
            words.setdefault(k,[]).append(('VA',n,k));
            if rva:words.setdefault(k-BASE,[]).append(('RVA-shape',n,k))
    for n,lo,en,z,reg,slot,cleanup,desc,member in METHODS:
        for role,a,b in [('body',lo,z),('registration',reg,reg+37)]:
            x,y=img.pad(a,b);add(n+'.'+role+'.prepad',x,a);add(n+'.'+role,a,b);add(n+'.'+role+'.postpad',b,y)
        add(n+'.CRTslot',slot,slot+4);add(n+'.cleanup',cleanup,cleanup+10,False);add(n+'.descriptor',desc,desc+44,False);add(n+'.name',member,member+len(n)+1,False)
    for va,word in CELLS.items():
        add('cell.'+hex(va),va,va+(5 if va==0x687338 else 4))
        if va!=0x687338:add('resolved-handler.'+hex(va),BASE+word,BASE+word+1,False)
    add('cell.0x696532',0x696532,0x696536)
    return words,spans

def windows(data, wanted):
    # All byte offsets, including offsets spanning mapped section boundaries and header gaps.
    # Native view is only used when native order matches; fallback is explicit little endian.
    out=[]
    for d in range(4):
        n=(len(data)-d)//4;v=memoryview(data)[d:d+4*n]
        words=v.cast('I') if sys.byteorder=='little' else (w for w, in struct.iter_unpack('<I',v))
        for j,w in enumerate(words):
            if w in wanted:out.append((4*j+d,w))
    return sorted(out)

def relwindows(img,aw):
    # Serialized relative-field equality only: no constructed execution path or alternate decode.
    _,o,_,a,extent=img.text; area=img.b[o:o+extent]; ans=[]
    for m in re.finditer(rb'[\x70-\x7f\xe0-\xe3\xeb\xe8\xe9\x0f]',area):
        i=m.start();k=area[i];pre=1;w=1
        if k==15:
            if i+2>extent or area[i+1] not in range(0x80,0x90):continue
            pre=2;w=4
        elif k in (232,233):w=4
        z=i+pre+w
        if z>extent:continue
        displacement=int.from_bytes(area[i+pre:z],'little',signed=True); dest=a+z+displacement
        if dest in aw:ans.append((a+i,pre+w,dest))
    return ans

def read_listing(raw, wanted, watch, spans):
    # Positions in artifact rows are sorted; a numerically equal unique/register offset is NOT a ram reference.
    # Search *all* varnode spellings (including outputs) and separately potential intersecting ram extents.
    # Exact pinned export layout has no whitespace; prefixes are prefilters with exact numeric check below.
    area={v for _,a,z,_ in spans for v in range(a,z)}; known=set(wanted);near={v-d for v in area for d in range(1,32)}
    prefix={str(v).encode()[:-2] for v in known|near}; token=re.compile(rb'\["(?:ram|const|register|unique)",(?:'+b'|'.join(sorted(prefix))+rb')\d{2},')
    rows={};hits=[];locals_=Counter();local_digest=hashlib.sha256();nrows=0;nbytes=0;prev=0;end=iter(sorted(watch|area));cur=next(end,None);ram_widths=Counter();ram_re=re.compile(rb'\["ram",\d+,(\d+)\]')
    for line in gzip.GzipFile(fileobj=io.BytesIO(raw)):
        p,q,tail=line[1:].split(b',',2);pc=int(p);width=int(q);need(pc>=prev and width>0,'ambiguous listing boundaries');prev=pc+width; nrows+=1;nbytes+=width
        while cur is not None and cur<pc:cur=next(end,None)
        overlaps=(cur is not None and cur<prev); contains=token.search(tail)
        if b'["ram",' in tail:ram_widths.update(ram_re.findall(tail))
        if not (overlaps or contains):continue
        _,_,mn,ops=json.loads(line); r=(pc,width,mn,ops); keep=overlaps
        for j,(op,out,ins) in enumerate(ops):
            for field,node in [('out',out),*[(str(i),v) for i,v in enumerate(ins)]]:
                if node is None:continue
                sp,val,sz=node
                if not isinstance(val,int):continue
                if sp=='ram':need(sz<=32,'unhandled ram extent')
                ds=wanted.get(val,())
                if ds and sp in ('register','unique'):
                    locals_[(sp,val,sz)]+=1;local_digest.update(f'{pc},{j},{field},{sp},{val},{sz}\n'.encode());continue
                if ds and sp in ('const','ram'):
                    for mode,scope,res in ds:hits.append((pc,j,op,field,sp,val,sz,mode,scope,res));keep=True
                # Non-transfer ram storage crossing INTO a watched interval, rather than starting inside it.
                if sp=='ram' and op not in DIRECT and val in near:
                    for name,a,z,_ in spans:
                        if val<a<val+sz:hits.append((pc,j,op,field,sp,val,sz,'RAM-extent',name,a));keep=True
        if keep:rows[pc]=r
    need((nrows,nbytes)==(1422697,4409493) and max(map(int,ram_widths))<=32,'listing/typed storage overlap coverage');return rows,hits,locals_,local_digest.hexdigest(),{k.decode('ascii'):v for k,v in ram_widths.items()}

def site_rows(data, pcs, spans):
    want=set(pcs); area={v for _,a,z,_ in spans for v in range(a,z)};result={}; targets=[];n=0
    ss=io.BytesIO(data);need(ss.readline()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n','site header')
    for line in ss:
        fields=line.rstrip(b'\n').split(b'\t');pc=int(fields[0],16);t=int(fields[6],16) if fields[6] else None;n+=1
        if t in area: targets.append((pc,t));want.add(pc)
        if pc in want or pc in area:result[pc]=[x.decode('ascii') for x in fields]
    need(n==1422697,'site coverage');return result,targets

def direct_info(row):
    pc,w,m,ops=row
    refs=[i[0][1] for op,o,i in ops if op in DIRECT and i and i[0][0]=='ram'];return refs

def exact_relative(img,row):
    pc,w,m,_=row;b=img.get(pc,w);refs=direct_info(row);need(len(refs)==1,'non-unique direct transfer '+hex(pc));t=refs[0]
    if b[:1] in (b'\xe8',b'\xe9') and w==5:pre=1
    elif w==6 and b[0]==15 and b[1] in range(128,144):pre=2
    elif w==2 and (b[0] in range(112,128) or b[0] in range(224,228) or b[0]==235):pre=1
    else:raise ValueError('unsupported relative encoding '+hex(pc))
    d=(t-(pc+w)).to_bytes(w-pre,'little',signed=True);need(b[pre:]==d,'relative bytes disagree with listing '+hex(pc));return t

def owner_rows(b):return {int(r['entry_va'],16):r for r in columns(b)}

def check_array(img):
    # Independent self-describing six-DWORD header, not an aligned-table guess.
    desc=0x8cd614; rec=struct.unpack('<6I',img.get(desc,24));size,stride,flags,datasize,n,base=rec
    need((size,stride,n,datasize)==(24,16,256,256),'unlisted array extent descriptor');table=img.get(base,stride*n);first=ui(table,0)
    for j,(p,k,code,z) in enumerate(struct.iter_unpack('<4I',table)):
        need((p,k,code,z)==(first,j,0x8000000c+(j<<8),0),'array shape or ordinal mismatch')
    return {'descriptor':hex(desc),'descriptor_bytes':img.get(desc,24).hex(),'array':hex(base),'count':n,'stride':stride,'bytes_sha256':sha(table),'template':['repeated absolute '+hex(first),'ordinal i','0x8000000c + i * 0x100','0']},base,base+n*stride

def catch_witness(img,cell):
    # All addresses used here are unexecuted record references, including the final address-taken label.
    r,off,_,va,virt=img.table; out=[]
    for m in re.finditer(re.escape(struct.pack('<I',0x19930522)),img.b[off:off+virt]):
        q=va+m.start();_,_,_,n,tr=struct.unpack('<5I',img.get(q,20));need(n<500,'unrecognized FuncInfo census')
        for i in range(n):
            slot=tr+20*i;count,tab=struct.unpack('<II',img.get(slot+12,8));need(count<500,'catch count')
            if tab<=cell<tab+16*count and (cell-tab)%16==12:out.append([hex(q),hex(slot),hex(tab),count,hex(cell),hex(img.u(cell))])
    need(len(out)==1,'catch slot provenance');return out[0]

def baseline_data(a):
    r=a.root.resolve();base=(r/a.baseline).resolve(); site_sha,cat_sha,index_sha=a.baseline_sha,a.baseline_catalog_sha,a.baseline_index_sha
    w38=base==(r/'runs/sho-string-sentinels-913311e/generated').resolve();w40=base==(r/'runs/sho-backward-methods-913311e/generated').resolve();need(w38 or w40,'only named W38/W40 baselines');need((site_sha,cat_sha,index_sha)==(W38 if w38 else (W40SITE,W40CAT,W40INDEX)),'unrecognized baseline identity')
    ind=json.loads(pinned(base.parent/'INDEX.json',index_sha));cat=json.loads(pinned(base/'generated.json',cat_sha));files=ind['integrity'];need((files['generated/sites.tsv'],files['generated/generated.json'],cat['files']['sites.tsv'],cat['inputs']['client'],cat['inputs']['listing'])==(site_sha,cat_sha,site_sha,CLIENT,LIST),'baseline chain');need(cat['inputs']['functions']==(W22OWN if w38 else W40OWN),'baseline owner pin');return pinned(base/'sites.tsv',site_sha),pinned(base/'program.cpp',cat['files']['program.cpp']),w38


def edge_index(program):
    m=re.search(rb'static constinit const std::array<CallEdge,(\d+)> edges\{\{\n(.*?)\}\};\n',program,re.S);need(m,'missing ordinary call array');result={};last=-1
    for line in m[2].splitlines():
        parts=re.fullmatch(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(,FrameAction::(?:open|close),[0-9]+,0x[0-9a-f]+,0x[0-9a-f]+)?\},',line);need(parts,'malformed call table row');p,t,n=(int(v,16) for v in parts.groups()[:3]);need(p>last,'duplicate or unordered physical call record');last=p;result[p]=(t,n) if parts[4] is None else (t,n,parts[4])
    need(len(result)==int(m[1]),'wrong ordinary call table count');return result


def linked_literal_record(row,site,encoding,offset,word,edges):
    """Compare graph, field bytes, W38/W40 role and original call-table row; never interprets either."""
    pc,w,m,ops=row;need(w==5 and len(encoding)==w and offset in (0,1),'window not contained in listed transfer');need(int.from_bytes(encoding[offset:offset+4],'little')==word,'numeric window mismatch');need(site[4]==m and site[3] and site[7]=='','signed site does not describe ordinary transfer');t=int(site[6],16)
    if m=='CALL':
        expected=[['INT_SUB',['register',16,4],[['register',16,4],['const',4,4]]],['STORE',None,[['space','ram',0],['register',16,4],['const',pc+w,4]]],['CALL',None,[['ram',t,4]]]]
        need(site[5]=='call' and ops==expected and edges.get(pc)==(t,pc+w),'typed/physical call row mismatch');opcode=b'\xe8'
    else:
        need(m=='JMP' and site[5]=='branch' and ops==[['BRANCH',None,[['ram',t,4]]]] and pc not in edges,'typed branch row mismatch');opcode=b'\xe9'
    need(encoding==opcode+struct.pack('<i',t-(pc+w)),'serialized relative field inconsistent with literal target');return t


def method_ingress(method,src,value,role):
    n,lo,e,z,reg,*_=method
    return (lo<=src<z and role in {'typed-cbranch','typed-branch','typed-return-label','FPU-instruction-pointer-label'}) or (value==e and src==reg and role=='pushed-literal-data')

def project(b,sites,choose):
    if not choose:return sha(b),[]
    repl={}; changed=[]
    for p,r in sites.items():
        if 0x43d3b0<=p<0x43d439:
            need(not r[3],'baseline player already owned');nr=r.copy();nr[3]='0x43d430'
            if nr[7]=='call-unowned-resume':need(nr[4]=='CALL' and nr[5]=='stop' and nr[6],'ordinary call ledger');nr[5]='call';nr[7]=''
            repl[(r[0]+'\t').encode()]=( ('\t'.join(r)+'\n').encode(), ('\t'.join(nr)+'\n').encode());changed.append(nr)
    need(len(repl)==48,'player coverage');h=hashlib.sha256();start=0
    for old,new in [v for k,v in sorted(repl.items())]:
        p=b.find(b'\n'+old,start-1 if start else 0);need(p>=0,'missing immutable site row');p+=1;h.update(memoryview(b)[start:p]);h.update(new);start=p+len(old)
    h.update(memoryview(b)[start:]);return h.hexdigest(),changed

def main(a):
    root=a.root.resolve();selection=selected(pinned(a.approved,a.approved_sha));bs,program,w38=baseline_data(a);edges=edge_index(program);x=root/'runs/sho-script-owners-913311e/export';owners=owner_rows(pinned(x/'functions.tsv',W22OWN));img=Image(pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',CLIENT));word,spans=domains(img);aw={v for v,t in word.items() if any(mode=='VA' for mode,_,_ in t)};rel=relwindows(img,aw)
    old_owners=pinned(x/'functions.tsv' if w38 else root/'runs/sho-backward-methods-913311e/export/functions.tsv',W22OWN if w38 else W40OWN);lines=old_owners.splitlines(keepends=True);before=0;last=0
    for line in lines[1:]:
        entry,*_,span=line.rstrip(b'\n').split(b'\t');p=int(entry,16);need(last<p,'old owner sorting');last=p;before+=p<0x43d430
        for component in span.split(b';'):
            lo,hi=(int(z,16) for z in component.split(b'-'));need(all(hi<m[1] or lo>=m[3] for m in METHODS),'candidate intersects prior owner bytes')
    if selection:lines.insert(before+1,b'0043d430\tFUN_0043d430\t0\tDEFAULT\t137\t0043d3b0-0043d438\n')
    after_owner=sha(b''.join(lines)) if selection else sha(old_owners)
    witness,ar,az=check_array(img);catch=catch_witness(img,0x9aa7e4);watch=set();mapped={}
    aux={q:[('auxiliary-data-VA','record-corroborator',q)] for q in (0x8cd614,ar,0xa38de0,0xa38f48,0xa390a8,0xa50360,0x941a38,0x941a98)};allwords=word|aux;allraw=windows(img.b,allwords);raw=[(o,v) for o,v in allraw if v in word];auxraw=[(o,v) for o,v in allraw if v in aux]
    for o,v in auxraw:
        _,p=img.section_at(o,4);need(p is not None,'unexpected unbacked corroborating record');watch.update(range(p,p+4))
    for o,w in raw:
        sec,v=img.section_at(o,4);mapped[o]=(sec,v)
        if v is not None:watch.update(range(v,v+4))
    for v,n,t in rel:watch.update(range(v,v+n))
    # Known covering records required for the unlisted array/old data-table corroborations.
    watch.add(0x48f754);watch.update({img.u(q) for q in (0x941a64,0xa38e90,0xa38ff8,0xa39158,0xa503cc)});watch.update([0x68b710,0x68733d,0x694b8e,0x4972a0,0x530388]);watch.update(range(ar,az))
    watch.update(v for v in word if img.text[3]<=v<img.text[3]+img.text[4])
    rows,allhits,locs,locsha,widths=read_listing(pinned(x/'indexed/sho.text.jsonl.gz',LIST),allwords,watch,spans);starts=sorted(rows);hits=[h for h in allhits if h[7]!='auxiliary-data-VA'];auxhits=[h for h in allhits if h[7]=='auxiliary-data-VA']
    def covers(v):
        if v is None:return None
        i=bisect_right(starts,v)-1
        if i>=0 and v<starts[i]+rows[starts[i]][1]:return rows[starts[i]]
        return None
    sites,ledger=site_rows(bs,rows,spans)
    def row_info(r):
        if not r:return None
        p,w,m,op=r;s=sites[p];need((int(s[1]),int(s[2]),s[4])==(w,len(op),m),'listing/site mismatch '+hex(p));return {'pc':hex(p),'size':w,'mnemonic':m,'pe_bytes':img.get(p,w).hex(),'owner':s[3],'kind':s[5],'target':s[6],'reason':s[7]}
    witness['listed_rows_in_array_not_at_contact']=[row_info(rows[p]) for p in starts if ar<=p<az]
    auxiliary={hex(k):{'raw_sources':[(hex(o),hx(img.section_at(o,4)[1])) for o,v in auxraw if v==k],'typed_sources':[{'row':row_info(rows[h[0]]),'op_index':h[1],'field':h[3],'varnode':[h[4],hex(h[5]),h[6]]} for h in auxhits if h[5]==k]} for k in aux}
    need([(h[0],h[2],h[3],h[4]) for h in auxhits if h[5]==0x8cd614]==[(0x650afd,'COPY','0','const')],'independent typed array descriptor reference');need([(o,v) for o,v in auxraw if v==ar]==[(img.offset(0x8cd628,4),ar)],'record run is not uniquely anchored')
    type_report=[]
    for p,j,op,field,sp,v,sz,mode,domain,dest in hits:
        pc,w,m,ops=rows[p];s=sites[p]
        if mode=='RAM-extent':role='direct-storage-extent'
        elif sp=='ram' and op in DIRECT and field=='0':role='typed-'+op.lower()
        elif sp=='ram':role='typed-storage'
        elif m in ('CALL','CALLF') and op=='STORE' and field=='2' and v==p+w:role='typed-return-label'
        elif m=='PUSH' and op=='COPY' and field=='0' and sp=='const' and sz==4:role='pushed-literal-data'
        elif m.startswith('F') and op=='COPY' and field=='0' and ops[j][1]==['register',0x10ac,4] and v==p:role='FPU-instruction-pointer-label'
        elif ops[j][1] and ops[j][1][0]=='unique' and op=='COPY' and m=='PUSH':role='push-operand-literal'
        else:role='typed-literal-'+op.lower()+'-'+field
        if mode=='RVA-shape':need(v in rows and ((sp=='ram' and op in DIRECT and s[6]==hex(v)) or (sp=='const' and role=='typed-return-label')),'hypothetical RVA is not the independent listed VA');
        actual=row_info(rows[v]) if v in rows else None
        type_report.append({'source':hex(p),'owner':s[3],'mnemonic':m,'op_index':j,'operator':op,'field':field,'space':sp,'word':hex(v),'width':sz,'interpretation':mode,'area':domain,'matched_address':hex(dest),'role':role,'source_kind':s[5],'source_reason':s[7],'literal_VA_site_if_listed':actual,'ordinary_baseline_call_record':p in edges and len(edges[p])==2,'execution_authorized':False})
    def absolute_push(v,w):
        rr=covers(v);need(rr and rr[2]=='PUSH' and rr[0]+1==v and rr[1]==5 and img.get(rr[0],5)==b'\x68'+struct.pack('<I',w) and any(op=='COPY' and inp==[['const',w,4]] for op,o,inp in rr[3]),'PUSH field '+hex(v));return row_info(rr)
    def classify(v,w,mode,dest):
        rr=covers(v)
        if v in CELLS and v!=0x687338 and mode=='VA':
            need(img.u(v)==CELLS[v] and v%4==0 and img.section_at(img.offset(v,4),4)[0]=='.rdata','lost W40 cell');h=BASE+w;ps=[q for q,z in raw if z==h];need(len(ps)==1 and h in rows,'resolved RVA source/start');s,p=img.section_at(ps[0],4);push=absolute_push(p,h);need(s=='.text' and img.get(push_pc:=int(push['pc'],16),12)[5:]==bytes.fromhex('64a10000000050'),'typed installer shape');return 'preserved-RVA-record-not-absolute-pointer',{'stored':hex(w),'separate_resolved_VA':hex(h),'resolved_label':row_info(rows[h]),'sole_PUSH':push,'next_bytes':img.get(push_pc+5,7).hex(),'requires_separate_full_table_identity':True,'address_taken_and_held':True}
        if rr and rr[2] in ('CALL','JMP') and rr[0]<=v and v+4<=rr[0]+rr[1] and rr[1]==5 and len(direct_info(rr))==1:
            p=rr[0];s=sites[p];fieldoff=v-p;t=linked_literal_record(rr,s,img.get(p,5),fieldoff,w,edges);need(t in rows,'direct target not listed');owner=int(s[3],16);need(any(int(lo,16)<=p<=p+4<=int(hi,16) for lo,hi in (part.split('-') for part in owners[owner]['inclusive_ranges'].split(';'))),'source owner does not cover field');return ('opcode-and-first-three-displacement-bytes' if fieldoff==0 else 'four-byte-relative-displacement'),{'cover':row_info(rr),'field_offset':fieldoff,'full_displacement':img.get(p+1,4).hex(),'direct_target':hex(t),'target_is_named_owner_entry':t in owners,'target_listed':row_info(rows[t]),'literal_equals_typed_address':t==w,'typed_operation_record':rr[3],'original_CallEdge':list(map(hex,(p,*edges[p]))) if p in edges else None}
        if mode=='VA' and v in (q[5] for q in METHODS):
            name,_,_,_,reg,slot,*_=next(q for q in METHODS if q[5]==v);need(w==reg and v%4==0 and 0x8a4a48<=v<0x8a68d0 and owners[reg]['inclusive_ranges']==f'{reg:08x}-{reg+36:08x}','registration slot metadata');return 'blocked-registration-array-slot',{'slot_ordinal':(slot-0x8a4a48)//4,'registration':hex(reg)}
        if rr and mode=='VA' and rr[2]=='PUSH':return 'PUSH-immediate-data',absolute_push(v,w)
        if rr and mode=='VA' and rr[2]=='MOV' and rr[1]==5 and v==rr[0]+1:
            need(any(op=='COPY' and inp==[['const',w,4]] for op,out,inp in rr[3]),'descriptor MOV literal');return 'MOV-immediate-data',row_info(rr)
        if v is not None and ar<=v and v+4<=az:
            j,off=divmod(v-ar,16);need(off==2 and rr is None,'unexpected array field collision');return 'cross-DWORD-array-fields',{'row':j,'row_offset':off,'aligned_fields':[hex(z) for z in struct.unpack('<4I',img.get(ar+16*j,16))],'descriptor':witness['descriptor']}
        if v==0x9aa7e4 and mode=='RVA-shape':
            need(w==int(catch[-1],16) and owners[w]['name']=='Catch_All@'+f'{w:08x}','catch owner provenance');return 'absolute-catch-label-not-image-relative',{'FuncInfo_TryBlock_CatchTable_count_slot_value':catch,'owner':owners[w],'address_taken_and_held':True}
        if v in (0x941a66,0xa38e92,0xa38ffa,0xa3915a,0xa503ce) and mode=='RVA-shape':
            f=v-2;label=img.u(f);stride=20 if v in (0xa38e92,0xa38ffa,0xa3915a) else 16
            # Actual adjacent aligned words. Do NOT invent a typed code label at an unlisted VA.
            phases=[[hex(img.u(f+k*stride+j)) for j in (0,4)] for k in (-1,0,1)]
            need(all(img.text[3]<=int(l,16)<img.text[3]+img.text[4] for l,_ in phases) and img.u(f+4) in (0x49,0x10049),'aligned field signature')
            if v==0x941a66:
                count,base=struct.unpack('<II',img.get(0x941a98,8));need(count==5 and base+2*16+12==f and img.get(base+count*16,16)==bytes(16),'independent count/base field provenance');records=[struct.unpack('<4I',img.get(base+i*16,16)) for i in range(count)];need(all(tag and all(p==0 or img.text[3]<=p<img.text[3]+img.text[4] for p in ps) for tag,*ps in records),'counted record bounds');extra={'count':count,'base':hex(base),'source_of_count_base':hex(0x941a98),'neighbor_selectors':[hex(s[0]) for s in records],'terminal_bytes':'00'*16}
            else:
                # Recover the maximal equal-stride selector/size sequence around the matched scalar, before looking at any code label.
                base=f+4;finish=base+stride
                def item(a):return 32<=img.u(a)<128 and 0<img.u(a+4)<=16
                while item(base-stride):base-=stride
                while item(finish):finish+=stride
                need(base in aux and img.get(finish,stride)==bytes(stride),'no exact independent table-base corroborator');matching=[h for h in auxhits if h[5]==base];spaces=sorted(h[4] for h in matching);need(spaces==(['const','ram'] if base==0xa50360 else ['const']) and all(rows[h[0]][2]=='MOV' and h[2]=='COPY' and h[3]=='0' and h[6]==4 for h in matching),'table base does not match typed literal/field use');selectors=bytes(img.u(i) for i in range(base,finish,stride));extra={'base':hex(base),'count':len(selectors),'selectors':selectors.decode('ascii'),'source_sites':[[hex(h[0]),h[4]] for h in matching],'row_containing_0x49':(f+4-base)//stride,'next_field_size':img.u(f+8),'terminal_bytes':'00'*stride}
            return 'held-cancel-RVA-shape-across-aligned-data-words',{'stride':stride,'cell_offset':2,'previous_current_next_aligned_fields':phases,'current_aligned_word_is_named_owner':label in owners,'current_aligned_word_is_listed':label in rows,'record_boundaries':extra,'original_record_semantic_type':'record layout corroborated; function types of text-region numbers not proved or authorized'}
        if v is not None and mapped_by_va.get(v)=='.rsrc' and mode=='RVA-shape':
            for text in ('StringFileInfo','VarFileInfo'):
                s=text.encode('utf-16le')+b'\0\0';o=img.offset(v,4);start=img.b.rfind(s,max(0,o-len(s)),o+len(s));
                if 0<=start<=o and o+4<=start+len(s):return 'UTF16LE-version-resource-key-pair',{'string':text,'byte_offset':o-start,'preceding_WCHAR_header':[hex(x) for x in struct.unpack_from('<3H',img.b,start-6)]}
        return 'UNRESOLVED',{'cover':row_info(rr)}
    mapped_by_va={v:k for k,v in mapped.values()};raw_report=[]
    for o,w in raw:
        sec,v=mapped[o];
        for mode,name,d in word[w]:
            role,proof=classify(v,w,mode,d);target=covers(d);raw_report.append({'file_offset':hex(o),'section':sec,'source':hx(v),'bytes':img.b[o:o+4].hex(),'word':hex(w),'interpretation':mode,'area':name,'matched_address':hex(d),'matched_listing_tile':row_info(target),'offset_in_matched_tile':None if target is None else d-target[0],'role':role,'witness':proof})
    rreport=[]
    for v,n,t in rel:
        rr=covers(v); r=rows.get(v);role='unlisted-pattern' if rr is None else 'interior-pattern' if not r else 'not-a-listed-transfer';same=r and n==r[1] and direct_info(r)==[t]
        if same:exact_relative(img,r);role='listed-relative-record'
        elems=[]
        for k in range(v,v+n):
            x=covers(k); rec=row_info(x)
            if not elems or elems[-1]!=rec:elems.append(rec)
        origin=None
        if role=='interior-pattern':
            p,w,m,ops=rr;need(p<v and v+n<=p+w,'nested form crosses a listed boundary');offset=v-p
            if m in ('JMP','CALL'):
                dest=exact_relative(img,rr);need(w==5 and p+1<=v and sites[p][6]==hex(dest),'not nested in separate rel32');origin={'type':'inside-rel32','offset_within_instruction':offset,'actual_target':hex(dest),'operand_bytes':img.get(p+1,4).hex(),'typed_record':ops,'actual_kind':sites[p][5],'ordinary_CallEdge':list(map(hex,(p,*edges[p]))) if p in edges else None}
            else:
                need(m=='MOV' and w==6 and 2<=offset and img.get(p,2)==b'\x8b\x15','untyped nonboundary byte pattern');val=img.u(p+2);need(ops==[['COPY',['register',8,4],[['ram',val,4]]]],'nonbranch MOV RAM witness');origin={'type':'inside-MOV-absolute-RAM-field','offset_within_instruction':offset,'actual_ram':hex(val),'typed_record':ops}
        rreport.append({'source':hex(v),'bytes':img.get(v,n).hex(),'target':hex(t),'area':[d for mode,d,z in word[t] if mode=='VA'],'role':role,'origin':origin,'containers':elems})
    # Distinguish all old baseline ledger target records from typed scalar coincidences.
    lr=[{'source':hex(p),'target':hex(t),'site':sites[p]} for p,t in ledger];proj,changed=project(bs,sites,selection); post=None
    if a.post or a.owners or a.owners_sha:
        need(a.post and a.owners and a.owners_sha and not w38,'post requires actual W40 and pinned owners');op=(root/a.owners).resolve();pp=(root/a.post).resolve();identity=pp==(root/'runs/sho-backward-methods-913311e/generated').resolve() and op==(root/'runs/sho-backward-methods-913311e/export/functions.tsv').resolve();actual=pp==(root/'runs/sho-player-method-913311e/generated').resolve() and op==(root/'runs/sho-player-method-913311e/export/functions.tsv').resolve();need(actual or (identity and not selection and a.owners_sha==W40OWN),'post path scope; W40-as-itself only for unchanged identity control');own=owner_rows(pinned(op,a.owners_sha));need((0x43d430 in own)==selection and 0x44ff10 not in own,'post method ownership');
        if selection:need(own[0x43d430]['inclusive_ranges']=='0043d3b0-0043d438','post extent');
        need(a.owners_sha==after_owner,'post old-owner difference exceeds exact selected projection');pinned(pp/'sites.tsv',proj);post={'projected_site_sha256':proj,'owners_sha256':after_owner,'verified':True,'authority':False,'kind':'actual W41 static site/owner check' if actual else 'W40-as-itself unchanged identity only','actual_W41_post':actual}
    unknown=[x for x in raw_report if x['role']=='UNRESOLVED'];need(not unknown,'unresolved raw contact(s): '+str(unknown));realbody=[x for x in raw_report if x['interpretation']=='VA' and x['area'].endswith('.body')];need({(int(x['source'],16),int(x['word'],16)) for x in realbody}=={*CELLS.items(),(0x88f751,0x43d430),(0x890071,0x44ff10)},'unclassified or missing W40 observations');
    witness['auxiliary_corroborators']=auxiliary;witness['whole_export_RAM_width_counts']=widths;witness['projection']={'owners_sha256':after_owner,'baseline_owners_sha256':sha(old_owners),'sites_sha256':proj,'actual_post':post is not None and post['actual_W41_post']}
    # Only internal typed edges / continuations / FPU-labels plus known PUSH of each true entry. Unknown literal use is a barrier.
    for x in type_report:
        p=int(x['source'],16);dest=int(x['matched_address'],16)
        if x['area'].endswith('.body') and x['interpretation']!='RVA-shape':
            method=next(m for m in METHODS if x['area'].startswith(m[0]+'.'));need(method_ingress(method,p,dest,x['role']),'unexpected typed body alias '+str(x))
    for obs in rreport:
        need(obs['role'] in ('listed-relative-record','interior-pattern') and len(obs['containers'])==1 and obs['containers'][0] is not None,'unexplained serialized relative window');
        if obs['role']=='listed-relative-record':
            p,t=(int(obs[k],16) for k in ('source','target'));need(any(m[1]<=p<m[3] and m[1]<=t<m[3] for m in METHODS),'relative entry from exterior')
    need([(p,r[4]) for p,r in sorted(sites.items()) if 0x44fe20<=p<0x44ff19 and any(op=='CALLIND' for op,o,ins in rows[p][3])]==[(0x44fe97,'CALL'),(0x44feb1,'CALL')],'held cancel CALLIND');
    return {'proof':'literal origin only; no runtime/handler/registration authority','selected':selection,'input_digests':{'image':CLIENT,'listing':LIST,'W22owners':W22OWN,'baseline_sites':a.baseline_sha,'catalog':a.baseline_catalog_sha,'index':a.baseline_index_sha,'approved':a.approved_sha},'scans':{'image_bytes':len(img.b),'all_four_byte_offsets':len(img.b)-3,'listing_rows':1422697,'typed_overlap_note':'all RAM/const numeric matches; local address-space collisions only accumulated, not code pointers','relative_scan':'.text file-backed bytewise near/short direct transfer encodings; no alternate instructions licensed','domains':[{'name':n,'start':hex(x),'end_exclusive':hex(y),'rva_shapes_also_scanned':rv} for n,x,y,rv in spans]},'array_witness':witness,'raw':raw_report,'typed':type_report,'local_varnode_offset_numerals':{'counter':[[sp,hex(v),w,n] for (sp,v,w),n in sorted(locs.items())],'occurrences_sha256':locsha},'serialized_relative_patterns':rreport,'baseline_ledger_targets':lr,'prospective_sites_sha256':proj,'changed_rows':changed,'post':post,'refusals':['all handler/installer, address-taken and registration authority unchanged','cancelCallback always held; two CALLIND retained','five resolved data words require independent complete table proof; no loader interpretation','W38 is preview only; physical W41 requires W40, independent generated/linked delta checks and Main decision']}

def controls():
    b=b'!'+struct.pack('<I',0x13579bdf)+b'!!';need(windows(b,{0x13579bdf})==[(1,0x13579bdf)],'alignment-negative control'); bad=[HEADER+PLAYER+PLAYER,HEADER+PLAYER.replace(b'player',b'cancelCallback'),HEADER+PLAYER.replace(b'0x43d430',b'0x43d3b0'),HEADER.replace(b'\n',b'\r\n'),HEADER+PLAYER.upper(),HEADER+PLAYER.rstrip(b'\n')];
    for v in bad:
        try:selected(v)
        except ValueError:continue
        raise ValueError('unapproved synthetic selection admitted')
    # Entirely invented record tuples and bytes; no guest operator runs.
    pc=0x100;target=0x345;ser=b'\xe8'+struct.pack('<i',target-pc-5);word=int.from_bytes(ser[:4],'little');reg=['register',16,4];row=(pc,5,'CALL',[['INT_SUB',reg,[reg,['const',4,4]]],['STORE',None,[['space','ram',0],reg,['const',pc+5,4]]],['CALL',None,[['ram',target,4]]]])
    site=[hex(pc),'5','3','0x80','CALL','call',hex(target),''];edge={pc:(target,pc+5)};good=(row,site,ser,0,word,edge);need(linked_literal_record(*good)==target,'invented direct record')
    wrong_ops=(*row[:3],row[3][:-1]+[['CALLIND',None,[['ram',target,4]]]])
    mismatch=[(wrong_ops,*good[1:]),(row,site,ser,1,word,edge),(row,site,ser,2,word,edge),(row,site,ser[:-1]+b'\x01',0,word,edge),(row,site,ser,0,word,{}),(row,site,ser,0,word,{pc:(target,pc+6)}),(row,site[:5]+['stop']+site[6:],*good[2:])]
    for args in mismatch:
        try:linked_literal_record(*args)
        except ValueError:continue
        raise ValueError('unproved synthetic literal admitted')
    toy=('n',100,140,149,200,400);need(method_ingress(toy,142,100,'typed-branch') and method_ingress(toy,200,140,'pushed-literal-data') and not any(method_ingress(toy,*z) for z in [(201,140,'pushed-literal-data'),(200,101,'pushed-literal-data'),(40,102,'typed-branch'),(102,102,'typed-storage'),(50,140,'typed-return-label')]),'synthetic ingress distinction');need(not selected(HEADER) and selected(HEADER+PLAYER),'control manifest choices');return {'unaligned_window':True,'rejected_manifest_shapes':len(bad),'rejected_changed_call_roles':len(mismatch),'rejected_incoming_roles':5,'header_only':True,'sole_canonical':True,'guest_used':False}

if __name__=='__main__':
    if sys.argv[1:]==['--synthetic']:print(json.dumps(controls(),sort_keys=True));raise SystemExit
    p=argparse.ArgumentParser();p.add_argument('--root',type=Path,required=True);p.add_argument('--baseline',type=Path,required=True);p.add_argument('--baseline-sha',required=True);p.add_argument('--baseline-catalog-sha',required=True);p.add_argument('--baseline-index-sha',required=True);p.add_argument('--approved',type=Path,required=True);p.add_argument('--approved-sha',required=True);p.add_argument('--post',type=Path);p.add_argument('--owners',type=Path);p.add_argument('--owners-sha');args=p.parse_args();print(json.dumps(main(args),indent=2,sort_keys=True))
