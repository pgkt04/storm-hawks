"""Static coordinates, not address-taken dispatch, relocation, or imported authority."""
from collections import Counter,defaultdict
import bisect
import gzip
import io
import json
import re
import struct
from common import BASE,need,table,tsv,vec,pin,sha
from access import LIST

def cut_roles(e,g):
    by_target=defaultdict(set)
    for i,targets in g.call.items():
        for t in targets:by_target[g.pc[t]].add(g.pc[i])
    # Authentication domain for resource/field coordinates, NOT host allocations.
    fields={}
    for lo,hi,name in [(0xa75000,0xa75068,'PE-template'),(0x7ffda000,0x7ffda068,'guest-private'),(0x7ffdb000,0x7ffdb004,'guest-vector'),(0xa6b0f4,0xa6b0f8,'PE-index'),(0x7ffde02c,0x7ffde030,'guest-TEB-coordinate')]:
        fields.update(dict.fromkeys(range(lo,hi),name))
    zones=defaultdict(set);scopes={}; cut=set()
    for p,t in e.rows.items():
        fs,owner,ix,slot,*_=t
        rng=range(min(fs,ix),slot+g.sz[g.ident(slot)]);cut.update(rng)
        for n in rng:zones[n].add('selected-window:'+hex(fs))
        for q in sorted(by_target[owner]):
            ci=g.ident(q);par=g.owner[ci];resume=q+g.sz[ci];end=resume+g.sz[g.ident(resume)];
            for n in range(q,end):zones[n].add('original-caller/resume:'+hex(q))
            for n in range(par,par+g.sz[g.ident(par)]):zones[n].add('original-caller-entry:'+hex(par))
            for upstream in sorted(by_target[par]):
                for n in range(upstream,upstream+g.sz[g.ident(upstream)]):zones[n].add('previous-caller:'+hex(upstream))
            scopes[q]=(par,owner,resume,tuple(sorted(by_target[par])))
    raw=e.image; nt=struct.unpack_from('<I',raw,60)[0];op=nt+24;sections=[struct.unpack_from('<8sIIII',raw,op+224+40*i) for i in range(struct.unpack_from('<H',raw,nt+6)[0])];_,v,rv,sz,fo=sections[0];need(rv==fo,'text offset');lo=BASE+rv;text=raw[fo:fo+min(v,sz)]
    def locate(off):
        for name,v,rv,sz,fo in sections:
            if fo<=off<fo+min(v,sz):return name.rstrip(b'\0').decode()+':'+hex(BASE+rv+off-fo)
        return 'unmapped-file'
    entries={t[1] for t in e.rows.values()}|{v[0] for v in scopes.values()}
    # All overlapping words (not just naturally aligned VAs), including PE control metadata.
    words=[]
    for v in sorted(fields.keys()|zones.keys()):
        literal=struct.pack('<I',v);start=0
        while (off:=raw.find(literal,start))!=-1:
            words.append((hex(v),fields.get(v) or ','.join(sorted(zones[v])),hex(off),locate(off)));start=off+1
    tsv(e.out/'coordinate-words.tsv','value coordinate file_offset origin',words)
    # Non-executing encoding-shaped direct references. A byte coincidence inside a
    # different listed instruction has no target proof and is tabulated separately.
    direct=[]; actual={}; f=io.BytesIO(e.sites);next(f)
    for line in f:
        p,_,_,o,m,k,t,w=line[:-1].split(b'\t')
        if t:actual[int(p,16)]=(int(t,16),m.decode(),k.decode())
    if zones:
        for m in re.compile(rb'(?=([\xe8\xe9]|\x0f[\x80-\x8f]|[\xeb\xe0-\xe3\x70-\x7f]))').finditer(text):
            o=m.start();opbytes=m.group(1);n=4 if opbytes[0] in (0xe8,0xe9,0x0f) else 1;k=o+len(opbytes)
            if k+n>len(text):continue
            target=lo+k+n+int.from_bytes(text[k:k+n],'little',signed=True)
            if target not in zones:continue
            p=lo+o;s=g.ident(p);prior=actual.get(p);proof='listed-'+prior[2] if prior and prior[0]==target else ('different-listed-operation' if s else 'not-a-listed-start');direct.append((hex(p),opbytes.hex(),hex(target),','.join(sorted(zones[target])),proof,hex(g.owner[s]) if s and g.owner[s] else '-'))
    tsv(e.out/'coordinate-relatives.tsv','pc opcode destination role evidence owner',direct)
    names=fields.keys()|zones.keys();leaf=re.compile(rb'\["(?:ram|const)",(?:'+b'|'.join(str(n).encode() for n in sorted(names))+rb'),\d+\]'); records=[];bands=0
    def inspect(row,kind):
        pc,n,form,ops=row;i=g.ident(pc);need(i and g.sz[i]==n,'literal audit ledger mismatch')
        for j,(op,d,ins) in enumerate(ops):
            for pos,node in [('output',d),*((str(k),x) for k,x in enumerate(ins))]:
                if node and node[0] in ('ram','const') and node[1] in names:
                    v=node[1];records.append((kind,hex(pc),hex(g.owner[i]) if g.owner[i] else '-',form,j,op,pos,node[0],hex(v),node[2],fields.get(v) or ','.join(sorted(zones[v]))))
    d=e.base.parent/'export/indexed';member=d/'sho.text.jsonl.gz';src=pin(member,LIST);nrows=0
    for row in table(e.compiled((d/'sho.text.jsonl.gz.tsv').relative_to(e.root).as_posix())):
        a,n=int(row['file_offset']),int(row['compressed_bytes']);buf=gzip.decompress(src[a:a+n]);nrows+=buf.count(b'\n');bands+=1;prev=-1
        for m in leaf.finditer(buf):
            if m.start()<=prev:continue
            start=buf.rfind(b'\n',0,m.start())+1;prev=buf.index(b'\n',m.start());inspect(json.loads(buf[start:prev]),'W6-listed')
    chosen={int(r['entry'],16) for r in table(e.compiled((e.base.parent/'proposed.tsv').relative_to(e.root).as_posix()))};added=0
    for line in e.compiled((e.base.parent/'trial/packets.jsonl').relative_to(e.root).as_posix()).splitlines():
        owner,row,ws,encoded=json.loads(line)
        if owner in chosen:
            added+=1
            if leaf.search(line):inspect(row,'W42-selected')
    need((bands,nrows,added)==(75,1422697,408),'lineage rows/pins');tsv(e.out/'coordinate-operands.tsv','source pc owner form ordinal opcode position space value width coordinate',records)
    index_rows=[r for r in records if r[-1]=='PE-index']
    need(len(index_rows)==55 and all(r[3:11]==('MOV',0,'COPY','0','ram','0xa6b0f4',4,'PE-index') for r in index_rows),'unexpected index binding literal')
    need(not any(r[-1] in ('guest-private','guest-vector','guest-TEB-coordinate','PE-template') for r in records),'unexpected absolute TLS memory source')
    authority_interiors=[r for r in direct if int(r[2],16) in cut and int(r[2],16) not in entries and r[4].startswith('listed-')]
    noncanonical_entries=[r for r in direct if int(r[2],16) in entries and r[1] in ('e8','e9') and not r[4].startswith('listed-')]
    return dict(text_rows=nrows,selected_packet_rows=added,words=len(words),typed_contacts=len(records),typed_counts=dict(Counter(r[-1] for r in records)),raw_relative_shapes=len(direct),direct_caller_lineage={hex(q):dict(owner=hex(o),target=hex(t),private_resume=hex(r),own_callers=list(map(hex,parents))) for q,(o,t,r,parents) in scopes.items()},confirmed_relatives=[list(r[:3]) for r in direct if r[4].startswith('listed-')],selected_raw_words=sum(int(r[0],16) in cut for r in words),listed_interior_entrances=authority_interiors,unresolved_near_entries=noncanonical_entries)
