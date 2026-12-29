"""Static correspondence between signed instruction records and sealed W42 C++ sites.
Never loads code from a package, invokes its compiler, or evaluates a guest operation.
"""
from collections import defaultdict, Counter
from pathlib import Path
from functools import lru_cache
import csv, gzip, hashlib, io, json, re

S='771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
C='1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
I='33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
R='2ef674c37a07f9a6603bcd3e6dd65886ed81d910f8ebb416258b7cb26968e98a'
OWN='bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
G='b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435'
PARENT='011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
PARENT_ROSTER='d6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
IMAGE='9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
TRIAL='add9ce887885527673427bf21e07bb3ac72c13f1ef27f5069f5e5135c7a0d640'
SECOND='3f780ada9e77edb1c36d7b80de350457dfcb7d77866b9a04494175fb59262681'
BASE='runs/sho-gap-methods-913311e/generated'
ROSTER='runs/sho-motion-helpers-913311e/inspection.tsv'

def req(ok, why):
    if not ok: raise ValueError(why)

def sha(data): return hashlib.sha256(data).hexdigest()

def checked(path,pin):
    data=path.read_bytes(); req(sha(data)==pin,'pin mismatch: '+str(path)); return data

def tsv(data): return list(csv.DictReader(io.StringIO(data.decode('ascii')),delimiter='\t'))

def packed(val): return json.dumps(val,separators=(',',':')).encode('ascii')

def packets(w):
    result={}
    for name,pin in [('trial',TRIAL),('second',SECOND)]:
        for l in checked(w/name/'packets.jsonl',pin).splitlines():
            e,(pc,n,form,ops),selector,raw=json.loads(l); req(pc not in result,'duplicate case')
            result[pc]=e,n,form,ops,bytes.fromhex(selector),bytes.fromhex(raw)
    return dict(sorted(result.items()))

# Compare *all* typed operands, preserving op order, storage category, width, register,
# unique identifier, alias pattern. Only literal constants/addresses may vary.
VAR=re.compile(rb'(\["(?:const|ram)",)([0-9]+)(,[0-9]+\])')
@lru_cache(12288)
def template(shape):
    vals=[]
    def mask(m):
        vals.append(int(m[2])); return m[1]+b'*'+m[3]
    return VAR.sub(mask,shape),tuple(vals)

PC_FIELD=re.compile(rb'(\["COPY",\["register",4268,4\],\[\["const",)([0-9]+)(,4\]\]\])')
def local_shape(shape,pc):
    def site(m):
        req(int(m[2])==pc,'nonlocal x87 PC literal'); return m[1]+b'PC'+m[3]
    return PC_FIELD.sub(site,shape) if b'4268,4]' in shape else shape
def correspondence(old,new,oldraw,newraw,form):
    if len(old)!=len(new): return None
    d=dict(zip(old,new)); rev=dict(zip(new,old))
    if len(d)!=len(rev) or any(d[x]!=y for x,y in zip(old,new)): return None
    diffs={x:y for x,y in d.items() if x!=y}
    if form.startswith('J'):
        # Target is the packet's literal final ram operand; do not derive it from EIP.
        k=2 if oldraw.startswith(b'\x0f') else 1
        return diffs if len(oldraw)==len(newraw) and oldraw[:k]==newraw[:k] else None
    if not diffs: return {} if oldraw==newraw else None
    if oldraw==newraw or len(oldraw)!=len(newraw): return None
    # Require that changed literal fields alone account for all changed original bytes.
    # No opcode/varnode or effective address is evaluated.
    masks=[]
    for a,b in diffs.items():
        matches=[]
        for n in (1,2,4,8):
            aa=a.to_bytes(16,'little')[:n]; bb=b.to_bytes(16,'little')[:n]
            for pos in range(1,len(oldraw)-n+1):
                if aa!=bb and oldraw[pos:pos+n]==aa and newraw[pos:pos+n]==bb:
                    matches.append(((1<<n)-1)<<pos)
        if not matches:return None
        masks.append(matches)
    changed=sum(1<<i for i,(a,b) in enumerate(zip(oldraw,newraw)) if a!=b)
    covers={0}
    for opts in masks:
        covers={p|q for p in covers for q in opts if not p&q}
    return diffs if any(not changed&~covered for covered in covers) else None

CASE=re.compile(rb'^case (0x[0-9a-f]+):\n// guest \1 size=(\d+) ops=(\d+) kind=(native|branch)\n([^\n]+)\n',re.M)
CALL=re.compile(rb'(op_[A-Za-z0-9_]+_[0-9a-f]{16})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u(?:ll)?)*)\)')
ARG=re.compile(rb'0x([0-9a-f]+)(ull|u)')

def mapped_call(line,oldpc,pc,form,table):
    m=CALL.search(line)
    if not m or not m[1].startswith(('op_'+form+'_').encode()) or int(m[2],16)!=oldpc:return None
    def repl(a):
        x=int(a[1],16); return hex(table.get(x,x)).encode()+a[2]
    oldargs=ARG.findall(m[3]); args=ARG.sub(repl,m[3])
    if len(set(oldargs))!=len(set(ARG.findall(args))):return None
    return m[1]+b'(m,'+hex(pc).encode()+args+b')'

def native(form): return form not in ('RET','CALL','MOVSD.REP')

def list_inputs(root,base,cat):
    idx=base.parent/'export/indexed'; inp=cat['inputs']; files={}
    for name in ['sho.text.jsonl.gz.tsv','sho.text.jsonl.gz.widths']:
        p=idx/name; files[name]=checked(p,inp['compiler'][p.relative_to(root).as_posix()])
    return (checked(idx/'sho.text.jsonl.gz',inp['listing']),tsv(files['sho.text.jsonl.gz.tsv']),files['sho.text.jsonl.gz.widths'])

def bands(inputs):
    listing,rows,widths=inputs
    for r in rows:
        off,n=int(r['file_offset']),int(r['compressed_bytes']); wo,wn=int(r['widths_offset']),int(r['widths_bytes'])
        yield int(r['band_va'],16),listing[off:off+n],widths[wo:wo+wn]

def walk(scan,widths):
    wp=0
    for l in gzip.GzipFile(fileobj=io.BytesIO(scan)):
        comma=l.index(b','); pc=int(l[1:comma]); shape=l[comma+1:-1]; n=l.count(b'["LOAD",')+l.count(b'["STORE",'); yield pc,shape,widths[wp:wp+n]; wp+=n
    req(wp==len(widths),'donor widths extent')

def discover(root,base,records,image,cat):
    # Build an independently reproducible selected-site index from static donor evidence.
    # Uniqueness is per signed row, not per disassembler spelling; each donor is rejoined at use.
    groups=defaultdict(dict); final={}
    for pc,(_,n,f,ops,sel,raw) in records.items():
        if native(f) and raw!=bytes.fromhex('8b2d5c468a00'):
            shape=packed([n,f,ops])[1:]; t,vals=template(local_shape(shape,pc)); k=(t,sel,raw[0]); g=groups[k]; g.setdefault((f,vals,raw),[]).append(pc)
    inp=list_inputs(root,base,cat)
    for exact,band,scan,ws in ((exact,*item) for exact in (True,False) for item in bands(inp)):
        if not groups:break
        fname=f'bands/{band:08x}.cpp'; src=checked(base/fname,cat['files'][fname]);
        code={int(m[1],16):m[5] for m in CASE.finditer(src)}
        seen=set()
        for dpc,ds,sel in walk(scan,ws):
            if dpc not in code:continue
            first=image[dpc-0x400000]; t,v=template(local_shape(ds,dpc)); k=(t,sel,first)
            if k not in groups:continue
            g=groups[k]; n=int(ds[:ds.index(b',')]); draw=image[dpc-0x400000:dpc-0x400000+n]; sk=(k,v,draw)
            if sk in seen:continue
            seen.add(sk)
            for variant,pcs in list(g.items()):
                f,vs,raw=variant
                if exact and draw!=raw:continue
                d=correspondence(v,vs,draw,raw,f)
                if d is None or mapped_call(code[dpc],dpc,pcs[0],f,d) is None:continue
                for pc in pcs:final[pc]=dpc
                del g[variant]
            if not g:del groups[k]
    missing=sorted((hex(pc),f,raw.hex()) for group in groups.values() for (f,_,raw),pcs in group.items() for pc in pcs)
    return final,missing

if __name__=='__main__':
    # Discovery prints the witness table to stdout. It never writes into the repository.
    import sys
    root=Path.cwd().resolve(); base=root/BASE; w=(root/ROSTER).parent
    records=packets(w); image=checked(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE)
    refs,missing=discover(root,base,records,image,json.loads(checked(base/'generated.json',C)))
    # The only three forms with no same-register donor; exact typed alpha-renaming
    # of literal register slots is checked again in the verifier, including output slots.
    anchors={0x49b015:0x4fe0f7,0x49b029:0x5db23c,0x49b03f:0x49c76b}
    req(set(anchors)=={int(p,16) for p,f,b in missing},'unexpected register witness set')
    refs.update(anchors)
    sys.stdout.buffer.write(('pc\tdonor\n'+''.join(f'{p:#x}\t{d:#x}\n' for p,d in sorted(refs.items()))).encode('ascii'))
