"""Selector/metadata-only recheck for the specific parent and consumer. Never evaluate listing operations."""
from collections import defaultdict
import csv,gzip,hashlib,io,json,re,struct
from pathlib import Path
R=Path('C:/Users/z/fun/Storm-Hawks-Skyrace'); W=Path('C:/Users/z/AppData/Local/Temp/sho-window-contracts-913311e/output/CharProof'); S=R/'runs/sho-shutdown-913311e/export/indexed'; G=R/'runs/sho-lifetime-913311e/generated'
H=lambda b:hashlib.sha256(b).hexdigest()
i=R/'Storm Hawks Sky Race/dev/game/sho.exe'; p=i.read_bytes(); assert H(p)=='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
l=S/'sho.text.jsonl.gz'; li=l.with_suffix('.gz.tsv'); wid=l.with_suffix('.gz.widths'); packed=l.read_bytes(); widths=wid.read_bytes(); index=li.read_bytes(); assert H(index)=='5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'; assert H(widths)=='dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'; assert H(packed)=='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
base=0x400000; parent=0x88f100; target=0x623e00; lit=0x8a86a8; nt=struct.unpack_from('<I',p,60)[0]; cnt=struct.unpack_from('<H',p,nt+6)[0]; sec=nt+24+struct.unpack_from('<H',p,nt+20)[0]; sections={}
for j in range(cnt):
    k=sec+40*j; v,va,r,off=struct.unpack_from('<4I',p,k+8); sections[p[k:k+8].split(b'\0')[0].decode()]=(base+va,v,r,off)
text,v,_,off=sections['.text']; ro,_,_,roff=sections['.rdata']; alias=[]
for name,(lo,vs,rs,ofs) in sections.items():
    raw=p[ofs:ofs+rs]
    for b in re.finditer(rb'(?=(.(?:\xf1\x88|\x86\x8a)\x00))',raw,re.S):
        va=int.from_bytes(b[1],'little')
        if parent<=va<parent+37 or lit<=va<lit+11:alias.append((hex(lo+b.start()),hex(va),name))
incoming=defaultdict(list); gaps=[]; last=text; gap_count=0; sd={}; bodies={}; selected={}

def note_gaps(a,b):
    global gap_count
    gap_count+=b-a
    for src in range(a,b):
        k=src-text+off; n=p[k];
        if n in (0xe8,0xe9): size,d=5,1
        elif n==15 and p[k+1]&0xf0==0x80:size,d=6,2
        elif n==0xeb or n&0xf0==0x70 or 0xe0<=n<=0xe3:size,d=2,1
        else:continue
        va=(src+size+int.from_bytes(p[k+d:k+size],'little',signed=True))&0xffffffff
        if parent<=va<parent+37:gaps.append((hex(src),hex(va)))

for m in csv.DictReader(io.StringIO(index.decode()),delimiter='\t'):
    b=int(m['band_va'],16); o,n,z,k=(int(m[field]) for field in ('file_offset','compressed_bytes','widths_offset','widths_bytes')); q=z
    for line in gzip.decompress(packed[o:o+n]).splitlines():
        va,length=(int(j) for j in line[1:line.index(b',',line.index(b',')+1)].split(b',')); end=q+line.count(b'["space",')
        if va>last:note_gaps(last,va)
        assert va>=last;last=va+length
        own=target if target<=va<=0x624124 else parent if parent<=va<parent+37 else None
        if own or b'"CALL"' in line or b'"BRANCH"' in line or b'"CBRANCH"' in line:
            row=json.loads(line); ops=row[3];
            if own:
                ws=list(widths[q:end]); raw=p[va-text+off:va-text+off+length].hex(); bodies.setdefault(own,[]).append((row,raw,ws));
                if va in (0x623e36,0x623e3e,0x623e44,0x623e46,0x623e47,0x623e4b,0x623e4f,0x623e53,0x623e6a,0x623eec,0x623ef7,0x623efd,0x623eff,0x623f00,0x623f04,0x623f11,0x88f100,0x88f102,0x88f107,0x88f10c,0x88f111,0x88f112):
                    selected[hex(va)]={'bytes':raw,'form':row[2],'offset':q,'ram_selectors':ws,'data_widths':[op[1][2] if op[0]=='LOAD' else op[2][2][2] for op in ops if op[0] in ('LOAD','STORE')]}
            for op,out,ins in ops:
                if op in ('CALL','BRANCH','CBRANCH') and ins[0][0]=='ram' and parent<=ins[0][1]<parent+37:incoming[hex(ins[0][1])].append((hex(va),op))
        q=end
    assert q==z+k
if last<text+v:note_gaps(last,text+v)
assert len(bodies[parent]) and len(bodies[target])==269
cpp=(G/'image_data.cpp').read_bytes(); page=re.search(rb'constexpr pcode::u8 page_8a8000\[\] =\r?\n(.*?);',cpp,re.S)[1]; raw=bytes(int(b,16) for b in re.findall(rb'\\x([a-f0-9]{2})',page)); assert b'{0x8a8000, Rights::read, prefix(page_8a8000)}' in cpp
begin=lit-0x8a8000; assert raw[begin:begin+11]==p[roff+lit-ro:roff+lit-ro+11]==b'Device/App\0'
for home,rows in sorted(bodies.items()):sd[hex(home)]={'instructions':len(rows),'joined_sha256':H(json.dumps(rows,separators=(',',':')).encode()),'canonical_ir_sha256':H(json.dumps([e[0] for e in rows],separators=(',',':')).encode())}
result={'widths':H(widths),'index':H(index),'referrer_widths':selected,'bodies':sd,'parent_known_direct':incoming,'parent_relative_gap_arrivals':gaps,'gap_bytes_scanned':gap_count,'absolute_words_into_parent_or_literal':alias,'image_data_cpp':H(cpp),'one_readonly_page':{'va':hex(0x8a8000),'byte_count':len(raw),'sha256':H(raw),'literal_offset':hex(begin),'through_nul_sha256':H(raw[begin:begin+11])}}
(W/'selectors.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8',newline='\n');print('parent/direct/gap/absolute:',dict(incoming),gaps,alias);print('joined:',sd);print('generated page:',result['one_readonly_page']);print('selectors:',selected)
