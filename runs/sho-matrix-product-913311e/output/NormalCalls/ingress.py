"""Static entry survey over all offsets inside each argument-establishing packet."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from flow import *
from bisect import bisect_left
from struct import iter_unpack

def indirect_len(b,pos,addr16):
    if pos+1>=len(b):return 0
    modrm=b[pos+1];mod,op,rm=modrm>>6,(modrm>>3)&7,modrm&7
    if op not in (2,3) or op==3 and mod==3:return 0
    if addr16:return 2+([2 if rm==6 else 0,1,2,0][mod])
    sib=mod!=3 and rm==4
    if sib and pos+2>=len(b):return 0
    return 2+int(sib)+([4 if rm==5 or sib and b[pos+2]&7==5 else 0,1,4,0][mod])

def check(d,gr,frames):
    inside=defaultdict(set);reasons=defaultdict(set);starts=defaultdict(set);coverage={}
    for pc,v in frames.items():
        a=v['first'];z=pc+5+d.row(pc+5)[1];o=v['owner'];seq=d.byown[o];i,j=bisect_left(seq,a),bisect_left(seq,z)
        need(i<j and seq[i]==a and seq[j-1]==pc+5 and all(p+d.row(p)[1]==q for p,q in zip(seq[i:j],seq[i+1:j])) and all(d.owner(q)==o for q in range(a,z)),'incorrect owned window')
        ranges=[(lo,hi) for lo,hi,own in gr.parts if own==o and lo<=a<z<=hi];coverage[pc]=dict(begin=a,end=z,partition=ranges)
        if len(ranges)!=1:reasons[pc].add('partition boundary')
        for q in range(a+1,z):inside[q].add(pc)
        starts[a].add(pc)
    def note(q,kind,p):
        for pc in inside.get(q,()):reasons[pc].add(f'{kind} {p:#x}->{q:#x}')
    for lo,hi,own in d.ranges:note(lo,'range entry',own)
    for c,(t,r) in gr.edges.items():note(t,'published entry',c);note(r,'published resume',c)
    for sw,targets in gr.switch.items():
        for target in targets:note(target,'published switch arm',sw)
    for shift in range(4):
        end=shift+((len(d.img)-shift)//4)*4
        for j,(q,) in enumerate(iter_unpack('<I',memoryview(d.img)[shift:end])):
            if q in inside:note(q,'absolute file word',4*j+shift)
    # Typed edges, including absolute literals in data operations, function
    # pointers and indirect destinations. Examine the entire W22 listing.
    prefixes=sorted({str(q)[:-2] for q in inside});needle=re.compile(rb'\["(?:ram|const)",(?:'+b'|'.join(p.encode() for p in prefixes)+rb')\d\d,')
    lo,end=d.code;b=d.img;near=defaultdict(list);inside_sources=set();first_entries=defaultdict(set)
    for m in re.finditer(rb'(?=[\xe8\xe9\xeb\x70-\x7f\xe0-\xe3]|\x0f[\x80-\x8f])',b[lo:end]):
        u=lo+m.start();op=b[u];n=4 if op in (15,0xe8,0xe9) else 1;j=u+(2 if op==15 else 1);q=IMAGEBASE+j+n+int.from_bytes(b[j:j+n],'little',signed=True)
        if q in inside:near[u+IMAGEBASE].append((q,'relative'))
        if q in starts:first_entries[q].add((u+IMAGEBASE,'relative'))
    # A possible indirect CALL can return to an ordinary site interior even
    # without encoding the destination as a constant. Enumerate actual source
    # offsets up to the x86 instruction limit before each protected endpoint.
    for q in inside:
        at=q-IMAGEBASE
        for p in range(at-15,at):
            if b[p]==0xe8 and p+5==at and p+IMAGEBASE not in inside[q]:near[p+IMAGEBASE].append((q,'call end'))
            if b[p]!=0xff:continue
            a16=p>0 and b[p-1]==0x67
            if p+indirect_len(b,p,False)==at or a16 and p+indirect_len(b,p,True)==at:near[p+IMAGEBASE].append((q,'FF call end'))
    candidates=sorted(set(near)|{p for g in first_entries.values() for p,_ in g});saved=0;x87=0
    for band in sorted(d.idx):
        data,_=d.band_data(band);sources=candidates[bisect_left(candidates,band):bisect_left(candidates,band+65536)];j=0
        if sources:
            for line in data.splitlines():
                sa,sn,_=line[1:].split(b',',2);a,n=int(sa),int(sn)
                while j<len(sources) and sources[j]<a:j+=1
                while j<len(sources) and sources[j]<a+n:
                    if sources[j]!=a:inside_sources.add(sources[j])
                    j+=1
                if j==len(sources):break
        checked=set()
        for match in needle.finditer(data):
            a=data.rfind(b'\n',0,match.start())+1
            if a in checked:continue
            checked.add(a);p,n,op,g=json.loads(data[a:data.index(b'\n',a)])
            for k,out,ins in g:
                for node in ins:
                    if node[0] not in ('ram','const') or node[1] not in inside:continue
                    q=node[1]
                    if k=='COPY' and out==['register',0x10ac,4] and ins==[['const',p,4]]:x87+=1;continue
                    if op=='CALL' and k=='STORE' and ins==[RAM,ESP,['const',p+n,4]] and p in inside[q] and q==p+5:
                        saved+=1
                        for pc in inside[q]-{p}:reasons[pc].add(f'foreign saved return {p:#x}->{q:#x}')
                    else:note(q,'typed '+k,p)
    for p,ds in near.items():
        if p not in inside_sources:
            for q,kind in ds:note(q,kind,p)
    policy=(d.root/'tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n');need(digest(policy)=='9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc','policy pin');denied={int(r['primary_va'],16) for r in csv.DictReader(policy.decode().splitlines(),delimiter='\t') if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    for pc,v in coverage.items():
        hits=denied & (set(range(v['begin'],v['end']))|{frames[pc]['owner'],T,SLOT}|set(range(T,T+6)))
        if hits:reasons[pc].add('checkpoint '+','.join(map(hex,sorted(hits))))
        v['first_relative_entries']=[p for p,_ in sorted(first_entries[v['begin']]) if p not in inside_sources]
    return {p:sorted(r) for p,r in reasons.items()},dict(coverage=coverage,embedded_sources=len(inside_sources),typed_call_saves=saved,x87_self_metadata=x87,overlapping_bytes=len(inside),switch_arms=sum(map(len,gr.switch.values())))
