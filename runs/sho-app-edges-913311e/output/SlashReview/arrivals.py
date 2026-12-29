"""Independent static target census. No disassembly, input imports, execution or IR interpretation."""
import argparse
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct

ROOT = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
BASE, TEXT_END = 0x400000,0x8a37f7
# Focus on the newly reviewed caller and helper; W20 already covers the entire child.
SPAN = ((0x42f170,0x42f1ab),(0x6233b0,0x623417))


def where(v):
    return next((a for a,b in SPAN if a<=v<b),None)


def pin(p,h):
    d=p.read_bytes()
    if hashlib.sha256(d).hexdigest()!=h: raise ValueError(str(p))
    return d


def census(root):
    w=root/'runs/sho-window-contracts-913311e/generated'
    img=pin(root/'Storm Hawks Sky Race/dev/game/sho.exe','9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    gaps=pin(w/'gaps.tsv','2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87')
    src=pin(root/'runs/sho-init-913311e/export/indexed/sho.text.jsonl.gz','fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    transfers=[]; gap_hits=[]; pointers=[]; raw_hits=[]; size=0; exceptional_constants=[]
    # Byte-pattern prefilter only; decode every potentially matching typed operand with JSON.
    # Decimal immediates in these tiny intervals have seven digits. Include every byte-width.
    names={str(v).encode() for lo,hi in SPAN for v in range(lo,hi)}
    pattern=re.compile(rb'\["(?:ram|const)",('+b'|'.join(sorted(names))+rb'),[0-9]+\]')
    with gzip.GzipFile(fileobj=io.BytesIO(src)) as f:
        for line in f:
            if not pattern.search(line): continue
            pc,_,_,ops=json.loads(line)
            for op,out,ins in ops:
                if op in ('CALL','CBRANCH','BRANCH') and ins and ins[0][0]=='ram' and where(ins[0][1]):
                    transfers.append((pc,op,ins[0][1]))
                else:
                    for v in [out,*ins]:
                        if v and v[0] in ('ram','const') and where(v[1]):exceptional_constants.append((pc,op,v))
    def candidate(i):
        t=img[i]; n=0
        if t in (0xe8,0xe9):n,k=5,1
        elif t==0x0f and 0x80<=img[i+1]<0x90:n,k=6,2
        elif 0x70<=t<0x80 or 0xe0<=t<0xe4 or t==0xeb:n,k=2,1
        if n:
            dest=i+BASE+n+int.from_bytes(img[i+k:i+n], 'little', signed=True)
            if where(dest):return (hex(BASE+i),img[i:i+n].hex(),hex(dest))
        return None
    for r in csv.DictReader(io.StringIO(gaps.decode('ascii')),delimiter='\t'):
        lo,hi=int(r['start'],16)-BASE,int(r['end_exclusive'],16)-BASE
        if hi-lo!=int(r['bytes']) or hashlib.sha256(img[lo:hi]).hexdigest()!=r['sha256']: raise ValueError('gap')
        size+=hi-lo
        for i in range(lo,hi):
            if (hit:=candidate(i)):gap_hits.append(hit)
    for lo,hi in SPAN:
        for high in set(struct.pack('<H',v>>16) for v in (lo,hi-1)):
            i=img.find(high,2)
            while i!=-1:
                v,=struct.unpack_from('<I',img,i-2)
                if lo<=v<hi:pointers.append((hex(i-2),hex(v)))
                i=img.find(high,i+1)
    # All near rel32 candidates in .text (including misaligned starts); short branches cannot
    # cross beyond 128 bytes from a span. No transfer is admitted just because its bytes match.
    for m in re.finditer(rb'(?=[\xe8\xe9]|\x0f[\x80-\x8f])',img,0):
        i=m.start()
        if 0x1000<=i<TEXT_END-BASE and (hit:=candidate(i)):raw_hits.append(hit)
    for lo,hi in SPAN:
        for i in range(lo-BASE-130,hi-BASE+126):
            if img[i] not in (0xe8,0xe9,0x0f) and (hit:=candidate(i)):raw_hits.append(hit)
    return {'scope':'typed direct targets, encoded relative candidates, unaligned image words; no computed entry or exception dispatch inferred',
            'transfers':[(hex(p),op,hex(q)) for p,op,q in transfers], 'other_typed_references':[(hex(p),op,v) for p,op,v in exceptional_constants],
            'gap_bytes':size,'gap_candidates':gap_hits,'image_words':pointers,'raw_candidates':raw_hits}


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__);cli.add_argument('--root',type=Path,default=ROOT);a=cli.parse_args()
    print(json.dumps(census(a.root),indent=2))
