# independent: Ghidra p-code straight-line resolver over bands; no capstone, no dataflow joins
import gzip,json,csv,collections,struct,sys
R='runs/sho-wave2-913311e/'
O=sys.argv[1]
idx=list(csv.DictReader(open(R+'export/indexed/sho.text.jsonl.gz.tsv'),delimiter='\t'))
t={int(r['site_va'],16):r for r in csv.DictReader(open(O+'/call_targets.tsv',newline=''),delimiter='\t')}
slots={int(r['iat_va'],16) for r in csv.DictReader(open('runs/sho-wave2-913311e/output/ImportPolicy/sites.tsv',newline=''),delimiter='\t') if r['image']=='sho.exe'}
fh=open(R+'export/indexed/sho.text.jsonl.gz','rb')
c=collections.Counter();bad=[]
for band in sys.argv[2:]:
    b=next(x for x in idx if int(x['band_va'],16)==int(band,16))
    fh.seek(int(b['file_offset']));raw=gzip.decompress(fh.read(int(b['compressed_bytes'])))
    st={};prev=None
    rows=[json.loads(l) for l in raw.splitlines()]
    tg={v[1] for r in rows for op in r[3] if op[0] in('BRANCH','CBRANCH') for v in op[2][:1] if v[0]=='ram'}
    for va,n,mn,ops in rows:
        if va!=prev or va in tg: st={}
        prev=va+n
        loc={}
        def g(v):
            if v[0]=='const':return ('c',v[1])
            if v[0]=='ram':return ('m',v[1]) if v[2]==4 else None
            return (loc if v[0]=='unique' else st).get(v[1]) if v[2]==4 else None
        for op,out,ins in ops:
            if op=='CALL' and va in t:
                x=t[va];c['CALL']+=1
                if int(x['static_target'],16)!=ins[0][1]: bad.append((hex(va),'direct'))
            if op=='CALLIND' and va in t:
                x=t[va];v=g(ins[0]);s=v[1] if v and v[0]=='m' and v[1] in slots else None
                got=int(x['iat_va'],16) if x['iat_va']!='-' and x['form']!='rel32' else None
                if s==got: c['agree-iat' if s else 'agree-unresolved']+=1
                elif s is None: c['mine-only:'+x['decision']]+=1
                else: bad.append((hex(va),x['decision'],x['reason'],x['source_w0'],hex(s)));c['pcode-only-or-conflict']+=1
            if out:
                v=g(ins[0]) if op=='COPY' else None
                if out[0]=='unique': loc[out[1]]=v
                elif out[0]=='register':
                    for k in list(st):
                        if k<out[1]+out[2] and out[1]<k+4: del st[k]
                    if v and out[2]==4: st[out[1]]=v
        if mn=='CALL':
            for k in (0,4,8): st.pop(k,None)
        elif any(o[0] in('BRANCH','BRANCHIND','RETURN') for o in ops): st={}
print(c,len(bad));print(*bad[:25],sep='\n')
