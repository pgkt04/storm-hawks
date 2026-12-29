"""Read-only typed byte def-use in emitted native paths, with matched static return edges."""
from collections import deque,defaultdict
from functools import lru_cache
from pathlib import Path
import gzip,json,re,sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from evidence import Data,SETUP,ROOT,read_kill,EXPOSED,table,digest

class Index:
    def __init__(self,d,base):
        self.d=d;self.ledger=(base/'sites.tsv').read_bytes();self.spans={};self.encoded={};last=None
        for m in re.finditer(rb'^0x([0-9a-f]{2})[0-9a-f]{4}\t',self.ledger,re.M):
            k=m[1]
            if k!=last:
                band=int(k,16)<<16;self.spans[band]=[m.start(),len(self.ledger)];
                if last is not None:self.spans[int(last,16)<<16][1]=m.start()
                last=k
        f=d.export/'indexed/sho.text.jsonl.gz';self.listing=f
        self.members={int(x['band_va'],16):x for x in table(f.with_suffix('.gz.tsv'))};self.edges={};self.callers=defaultdict(list)
        program=(base/'program.cpp').read_bytes()
        for m in re.finditer(rb'^\{(0x\w+),(0x\w+),(0x\w+)(?:,FrameAction::[^}]*)?\},$',program,re.M):
            pc,t,r=(int(s,16) for s in m.groups());self.edges[pc]=(t,r);self.callers[t].append(r)
    @lru_cache(maxsize=3)
    def band(self,b):
        r=self.members[b]
        with self.listing.open('rb') as s:s.seek(int(r['file_offset']));return gzip.decompress(s.read(int(r['compressed_bytes'])))
    @lru_cache(maxsize=8192)
    def label(self,p):
        b=p&~65535;lo,hi=self.spans[b];a=self.ledger.find(f'\n{p:#x}\t'.encode(),lo-1,hi)+1
        assert a and self.ledger[a:a+8]==f'{p:#x}'.encode();row=self.ledger[a:self.ledger.index(b'\n',a)].decode().split('\t')
        _,n,_,o,form,k,t,_=row
        return int(n),int(o,16) if o else 0,form,k,int(t,16) if t else None
    @lru_cache(maxsize=8192)
    def ops(self,p):
        if p in self.d.rows:return self.d.rows[p][3]
        b=self.band(p&~65535);q=f'[{p},'.encode();a=0 if b.startswith(q) else b.index(b'\n'+q)+1
        return json.loads(b[a:b.index(b'\n',a)])[3]
    @lru_cache(maxsize=8192)
    def flow(self,p):return read_kill(self.ops(p))

def byte_alias(ops,regs):
    """Conservative full/partial register COPY aliases and LOAD-through aliases, never values."""
    # Control consumers are only unqualified indirect calls/branches, never
    # the ordinary matched return. Temporaries are instruction-local nodes.
    aliases=set(regs);tmp=set();bad=False
    for op,out,inputs in ops:
        uses=any(k=='register' and not aliases.isdisjoint(range(r,r+w)) or k=='unique' and (r,w) in tmp for k,r,w in inputs)
        if uses and op in ('CALLIND','BRANCHIND'):bad=True
        if not out:continue
        k,r,w=out
        if k=='register':
            b=range(r,r+w);aliases.difference_update(b)
            if uses and op in ('COPY','LOAD','SUBPIECE','PIECE','CAST','INT_ADD','INT_SUB'):aliases.update(b)
        elif k=='unique':
            tmp.discard((r,w))
            if uses:tmp.add((r,w))
    return aliases,bad

def check(idx,pcs):
    veto={};proof={}
    for pc in pcs:
        work=deque([((pc+5,(),False),EXPOSED,{0,1,2,3},(pc+5,))]);seen={};ends=set();down=set();outer=set();euse=set()
        while work:
            node,dirty,alias,path=work.popleft();p,ret,escaped=node
            if node in seen and dirty<=seen[node][0] and alias<=seen[node][1]:continue
            prev=seen.get(node,(set(),set()));dirty=dirty|prev[0];alias=alias|prev[1];seen[node]=(dirty,alias)
            if len(seen)>8192:
                veto[pc]={'reason':'unclosed dataflow','pc':hex(p)};break
            n,own,form,k,t=idx.label(p);r,kill=idx.flow(p) if k in ('branch','native','ret','call') else (set(),set())
            if dirty&r:
                veto[pc]={'reason':'read-before-kill','pc':hex(p),'bytes':sorted(dirty&r),'path':[hex(v) for v in path]};break
            alias,bad=byte_alias(idx.ops(p),alias)
            if bad:
                veto[pc]={'reason':'result-derived indirect target','pc':hex(p),'path':[hex(v) for v in path]};break
            if not dirty and not alias:ends.add((p,'killed'));continue
            nxt=[]
            if k=='call':
                assert idx.edges[p]==(t,p+n) and idx.d.owner(t)==t and idx.d.owner(p)==idx.d.owner(p+n)==own
                if len(ret)>=16:
                    veto[pc]={'reason':'unclosed call depth','pc':hex(p)};break
                down.add((p,t,p+n));nxt.append((t,ret+(p+n,),escaped))
            elif k=='ret':
                if ret:nxt.append((ret[-1],ret[:-1],escaped))
                elif not escaped:
                    for v in idx.callers[own]:
                        assert idx.d.owner(v)==idx.d.owner(v-5) and idx.edges[v-5]==(own,v)
                        outer.add((p,v-5,v));nxt.append((v,(),True))
                    if not idx.callers[own]:ends.add((p,'no published direct caller'))
                else:ends.add((p,'matched caller returns'))
            elif k in ('native','branch'):
                for v in ([p+n] if form!='JMP' else [])+([t] if k=='branch' else []):
                    if v and idx.d.owner(v)==own:nxt.append((v,ret,escaped))
                    else:ends.add((p,'ownership boundary'))
            else:ends.add((p,k))
            for dest in nxt:work.append((dest,dirty-kill,alias,path+(dest[0],)))
        proof[pc]={'visited':len(seen),'boundaries':[(hex(p),k) for p,k in sorted(ends)],'calls':[[hex(v) for v in x] for x in sorted(down)],'caller_joins':[[hex(v) for v in x] for x in sorted(outer)]}
    return veto,proof

if __name__=='__main__':
    idx=Index(Data(),ROOT/'runs/sho-aligned-storage-913311e/generated');v,p=check(idx,SETUP);print(json.dumps({hex(k):x for k,x in v.items()},indent=2));print([(hex(k),x['visited']) for k,x in p.items()])
