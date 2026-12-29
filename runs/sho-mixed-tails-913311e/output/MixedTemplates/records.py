"""Static W46 data custody. Inputs are never imported or executed."""
from bisect import bisect_right
from collections import Counter, namedtuple
import csv, gzip, hashlib, io, json, struct
from pathlib import Path

INDEX='33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
CAT='1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
SITES='771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
GAPS='b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435'
OWN='bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
IMAGE='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LIST='fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
ROSTER='35f5d38a17d81b3eca6389e2974911fea9246d67bd8cde3e2b3961a460436f04'
TRIALS=['91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a','035f0f215419f8ab07ab880243dc8469c18f57a951299d5da6dc690c93fa8dc3','ccd0f475cfd6a4e59e7eae14f0bc07a61021cf241fd2000425e78395f7a812c4','bbcb7d8612aecc26f1c057ba2bbd34fc1aa1178d9294c6d03ea83ed3dad10500']
ANCESTORS={'sho-detached-methods-913311e':'011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c','sho-motion-helpers-913311e':'961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'}
Row=namedtuple('Row','entry pc size form ops widths raw layer origin')

def need(condition,why):
    if not condition: raise ValueError(why)

def sha(data): return hashlib.sha256(data).hexdigest()
def checked(p,h):
    data=p.read_bytes(); need(sha(data)==h,'pin '+str(p)); return data

def tsv(data): return csv.DictReader(io.StringIO(data.decode('ascii')),delimiter='\t')
def pack(value): return json.dumps(value,ensure_ascii=True,separators=(',',':'))

def walk(data,widths):
    i=0
    for line in data.splitlines():
        a,b=line.split(b',',1); n=line.count(b'["LOAD",')+line.count(b'["STORE",')
        yield int(a[1:]),b,widths[i:i+n]
        i+=n
    need(i==len(widths),'unaligned selector band extent')

class Corpus:
    def __init__(self,root,base,roster):
        self.root,self.base=root,base
        self.index=idx=json.loads(checked(base.parent/'INDEX.json',INDEX)); self.catalog=cat=json.loads(checked(base/'generated.json',CAT)); self.files=cat['files']; inp=cat['inputs']; need(idx['integrity']['generated/generated.json']==CAT and inp['listing']==LIST and inp['functions']==OWN and inp['client']==IMAGE and self.files['sites.tsv']==SITES and self.files['gaps.tsv']==GAPS and idx['live_clearance'] is False and idx['observed_gameplay'] is False,'W42 scope')
        self.image=checked(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
        pe=struct.unpack_from('<I',self.image,0x3c)[0];need(self.image[:2]==b'MZ' and self.image[pe:pe+4]==b'PE\0\0','PE header');sec=pe+24+struct.unpack_from('<H',self.image,pe+20)[0];count=struct.unpack_from('<H',self.image,pe+6)[0];optional=pe+24;need(struct.unpack_from('<H',self.image,optional)[0]==0x10b,'PE32 required');image_base=struct.unpack_from('<I',self.image,optional+28)[0]
        text_sections=[]
        for j in range(sec,sec+40*count,40):
            if self.image[j:j+8]==b'.text\0\0\0':
                virt,rva,size,raw=struct.unpack_from('<IIII',self.image,j+8);need(raw+size<=len(self.image),'text section outside image');text_sections.append((image_base+rva,image_base+rva+min(virt,size),raw))
        need(len(text_sections)==1,'single literal text section required');self.text=text_sections[0]
        d=base.parent/'export/indexed'; f=d/'sho.text.jsonl.gz'; self.listing=checked(f,LIST)
        def side(suffix):
            p=d/(f.name+suffix); return checked(p,inp['compiler'][p.relative_to(root).as_posix()])
        self.widths=side('.widths'); self.bands={int(r['band_va'],16):tuple(int(r[k]) for k in ('file_offset','compressed_bytes','widths_offset','widths_bytes')) for r in tsv(side('.tsv'))}
        spans={}
        for r in tsv(checked(roster,ROSTER)):
            a,b=(int(x,16) for x in r['ranges'].split('-')); need(int(r['entry'],16)==a and a<=b and (not spans or list(spans.values())[-1]<=a),'ordered contiguous roster spans'); spans[a]=b+1
        self.spans=spans; anchors=list(spans); self.owners={}
        def entry(pc):
            i=bisect_right(anchors,pc)-1; return anchors[i] if i>=0 and pc<spans[anchors[i]] else None
        for r in tsv(checked(base.parent/'export/functions.tsv',OWN)):
            self.owners[int(r['entry_va'],16)]=r['thunk']=='1'
            for span in r['inclusive_ranges'].split(';'):
                lo,last=map(lambda v:int(v,16),span.split('-')); j=bisect_right(anchors,last)-1
                need(j<0 or spans[anchors[j]]<=lo,'mixed bytes intersect owner range')
        rows={}
        def put(row,sel,raw,layer,origin):
            pc,n,form,ops=row; a=entry(pc)
            if a is None: return
            need(n==len(raw) and raw==self.raw(pc,n) and 0<n<=15 and pc+n<=spans[a],'raw or extent mismatch '+hex(pc))
            need(len(sel)==sum(op in ('LOAD','STORE') for op,_,_ in ops),'typed selector arity')
            if pc in rows:
                old=rows[pc]; need((old.size,old.form,old.ops,old.widths,old.raw)==(n,form,ops,sel,raw),'overlap disagreement '+hex(pc)); return
            rows[pc]=Row(a,pc,n,form,ops,sel,raw,layer,origin)
        for band in sorted({a&~65535 for a in spans}):
            for pc,tail,sel in walk(*self.band(band)):
                if entry(pc) is not None:
                    n,f,ops=json.loads(b'['+tail); put([pc,n,f,ops],sel,self.raw(pc,n),'w42-listed',None)
        specs=[(base.parent,'trial','seeds.tsv','w42-trial'),(roster.parent,'trial','seeds.tsv','w46-trial'),(roster.parent,'second','secondary.tsv','w46-second'),(roster.parent,'last','last.tsv','w46-last')]
        for (parent,folder,seed,layer),pin in zip(specs,TRIALS,strict=True):
            predecessor_gap='2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87' if layer=='w42-trial' else GAPS
            path=parent/folder; meta=json.loads(checked(path/'index.json',pin)); need(meta['authorized'] is False and meta['rollback_verified'] is True and meta['image']==IMAGE and meta['gaps']==predecessor_gap,'packet authority'); checked(parent/seed,meta['seeds']); data=checked(path/'packets.jsonl',meta['packets']).splitlines(); need(len(data)==meta['rows'],'packet size')
            for line in data:
                ori,row,sel,raw=json.loads(line); put(row,bytes.fromhex(sel),bytes.fromhex(raw),layer,ori)
        self.rows=dict(sorted(rows.items())); cursor={a:a for a in anchors}
        for pc,r in self.rows.items():
            need(pc==cursor[r.entry],'noncontiguous case'); cursor[r.entry]+=r.size
        need(cursor==spans and len(rows)==805 and sum(r.size for r in rows.values())==2086 and Counter(r.layer for r in rows.values())=={'w42-listed':134,'w42-trial':198,'w46-trial':343,'w46-second':124,'w46-last':6},'mixed union')
    def raw(self,pc,n):
        lo,hi,off=self.text;need(lo<=pc<=pc+n<=hi,'instruction outside file-backed text');i=off+pc-lo;return self.image[i:i+n]
    def band(self,k):
        a,n,b,m=self.bands[k];return gzip.decompress(self.listing[a:a+n]),self.widths[b:b+m]
    def payload(self,rel): return checked(self.base/rel,self.files[rel])
    def isolation(self):
        for k,h in self.files.items():
            with (self.base/k).open('rb') as f: need(hashlib.file_digest(f,'sha256').hexdigest()==h,'baseline '+k)
        native={n for n in self.files if n.endswith('.cpp')}; src=json.loads(self.payload('program.json'))['sources']; need(set(src)==native and len(src)==len(native) and all('review.cpp' not in x for x in src),'issued source list'); cm=self.payload('sources.cmake'); need(all(x.encode() in cm for x in native) and b'review.cpp' not in cm,'CMake boundary')
        for parent,h in ANCESTORS.items():
            d=self.root/'runs'/parent/'sources'; m=json.loads(checked(d/'manifest.json',h)); need(m['linked'] is False and m['runtime_authority'] is False and m['predecessor_index']==INDEX,'ancestor authority');
            for k,digest in m['files'].items(): checked(d/k,digest)
        return {'w42_catalog_files':len(self.files),'w42_native_sources':len(native),'prior_manifests':ANCESTORS}
