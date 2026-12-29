"""W40 static owner geometry. No decoder, operation evaluation, generated-code import or activation."""
import argparse
import csv
import gzip
import hashlib
import io
import json
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path
import re
import struct
import sys

IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
W1 = 'runs/sho-wave1-913311e/output/BindingIndex/bindings_ext.tsv'
W22 = 'runs/sho-script-owners-913311e/export/'
W39 = 'runs/sho-source-labels-913311e/labels.tsv'
IR = 'sho.text.jsonl.gz'
PINS = {IMAGE:'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
        W1:'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8',
        W39:'18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27',
        W22+'functions.tsv':'42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
        W22+'repair.json':'994e8b02d9edd0d809dff16eacdde0218b1c7a52251a51bc8663ad0605de34b9',
        W22+'indexed/index.json':'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'}
BASE = ('8e4cfc03c6d25f34b5fcc7530146054675343012217a47235569ab65b0ec5f26',
        '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64',
        '808177c37fa3fc4c562de60679ae9c38e6076582e05b9a27d458bd00b13b40c5')
SCOPE = {0x41fe40:'worldDrawEnabled',0x43d430:'player',0x44ff10:'cancelCallback',
         0x652000:'isKeyDown',0x6521a0:'axisDirection',0x815110:'setMasterVolume'}
HEADER = ('entry','name','registration','slot','destination','ranges')
JCC = ('JO','JNO','JC','JNC','JZ','JNZ','JBE','JA','JS','JNS','JP','JNP','JL','JGE','JLE','JG')
FLOW = frozenset(('CALL','CALLIND','RETURN','BRANCH','BRANCHIND','CBRANCH','CALLOTHER','UNIMPLEMENTED'))
DIRECT = frozenset(('CALL','BRANCH','CBRANCH'))
SITE_HEAD=b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
REG = ['register',16,4]
FIP = ['register',0x10ac,4]


def need(test, message):
    if not test:
        raise ValueError(message)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def pinned(path, expected):
    b = path.read_bytes()
    need(sha(b)==expected, f'hash mismatch: {path}')
    return b


def rows(b):
    return csv.DictReader(io.StringIO(b.decode('ascii'),newline=''),delimiter='\t')


def packed(header, lines):
    return (''.join('\t'.join(str(v) for v in row)+'\n' for row in [header,*lines])).encode('ascii')


class Image:
    def __init__(self, b):
        self.b=b
        u16=lambda p:struct.unpack_from('<H',b,p)[0]
        u32=lambda p:struct.unpack_from('<I',b,p)[0]
        p=u32(60); o=p+24
        need(b[:2]==b'MZ' and b[p:p+4]==b'PE\x00\x00' and u16(p+4)==0x14c and u16(o)==0x10b,'PE32')
        base=u32(o+28); self.secs=[]
        for i in range(u16(p+6)):
            k=o+u16(p+20)+40*i
            name,n,rva,raw,off=struct.unpack_from('<8sIIII',b,k)
            need(off+raw<=len(b),'section span'); self.secs.append((name.rstrip(b'\0').decode(),base+rva,min(raw,n),off))
        text=[v for v in self.secs if v[0]=='.text']; need(len(text)==1,'one text'); _,self.start,self.size,self.off=text[0]
    def word(self,va):
        offsets=[off+va-start for _,start,n,off in self.secs if start<=va<=start+n-4]
        need(len(offsets)==1,'nonunique mapped word');return struct.unpack_from('<I',self.b,offsets[0])[0]
    def code(self,va,n):
        i=va-self.start; need(0<=i<=self.size-n, f'unmapped listing {va:x}')
        return self.b[self.off+i:self.off+i+n]
    def locate(self,i):
        loc=[(s, v+i-p) for s,v,n,p in self.secs if p<=i<=p+n-4]
        return loc[0] if len(loc)==1 else ('file',None)


def relative(raw, m, pc):
    """Only corroborate a named, already-listed direct field; no new boundary discovery."""
    n=len(raw)
    if m=='CALL' and n==5: pre=b'\xe8'
    elif m=='JMP' and n in (2,5): pre=b'\xeb' if n==2 else b'\xe9'
    elif m in JCC and n in (2,6): pre=bytes([0x70+JCC.index(m)]) if n==2 else bytes([15,0x80+JCC.index(m)])
    else: return None
    if raw.startswith(pre): return pc+n+int.from_bytes(raw[len(pre):],'little',signed=True)
    return None


def relative_windows(img, watched):
    """Opaque byte fields at all offsets, not inferred instructions. Existing boundaries classify each hit."""
    first=img.off; end=first+img.size
    forms=[(bytes([op]),1) for op in (*range(0x70,0x80),*range(0xe0,0xe4),0xeb)]
    forms.extend((b,4) for b in (b'\xe8',b'\xe9',*(bytes((0xf,op)) for op in range(0x80,0x90))))
    hits=[]
    for sig,width in forms:
        off=img.b.find(sig,first,end)
        while off!=-1:
            k=off+len(sig); stop=k+width
            if stop<=end:
                signed=int.from_bytes(img.b[k:stop],'little',signed=True); va=img.start+off-first
                target=img.start+stop-first+signed
                if target in watched: hits.append((va,target,img.b[off:stop],width))
            off=img.b.find(sig,off+1,end)
    return sorted(hits)


@dataclass
class Site:
    pc:int; n:int; m:str; ops:list; owner:str; k:str; target:int|None; why:str; raw:bytes; line_sha:str; widths:bytes
    def controls(self):
        return [r for r in self.ops if r[0] in FLOW]
    def direct(self, kind):
        c=self.controls(); return self.target is not None and len(c)==1 and c[0][0]==kind and c[0][1] is None and c[0][2][0]==['ram',self.target,4] and relative(self.raw,self.m,self.pc)==self.target
    def ret(self):
        return self.m=='RET' and self.k=='ret' and self.target is None and not self.why and self.raw==b'\xc3' and self.controls()==[['RETURN',None,[['register',644,4]]]]


def steps(s, owners):
    end=s.pc+s.n
    if s.m=='RET':
        need(s.ret(),'ordinary RET'); return (), 'return'
    if s.m=='CALL':
        need(['STORE',None,[['space','ram',0],REG,['const',end,4]]] in s.ops,'explicit CALL resume field')
        if s.direct('CALL'):
            need((s.k,s.why)==('stop','call-unowned-resume') and s.target in owners and owners[s.target]['thunk']=='0','unreviewed call target/resume')
            return (end,), 'if-call-returns'
        need(len(s.controls())==1 and s.controls()[0][0]=='CALLIND' and s.raw[0]==0xff and (s.raw[1]>>3)&7==2 and (s.k,s.why,s.target)==('stop','not-near-direct-call',None),'unsupported CALL form')
        return (end,), 'if-indirect-returns/HELD'
    if s.m=='JMP' or s.m in JCC:
        need(s.k=='branch' and not s.why and s.direct('BRANCH' if s.m=='JMP' else 'CBRANCH'),'unverified branch')
        return ((s.target,) if s.m=='JMP' else (s.target,end)), ('jump' if s.m=='JMP' else 'two-way')
    need((s.k,s.target,s.why)==('native',None,'') and not s.controls(),'not plain fallthrough')
    return (end,), 'fallthrough'


def closure(entry, eligible, successors):
    pending=[entry]; visited={}; returns=set()
    while pending:
        p=pending.pop()
        if p in visited: continue
        need(p in eligible, f'outside/cross-gap/offcut successor {p:x}')
        dest, k=successors(p); visited[p]=(dest,k); pending.extend(dest)
        if k=='return': returns.add(p)
    need(visited.keys()==eligible, 'unreached listed tile (cannot clip)')
    # Existence of a syntactic terminal route; NOT a progress guarantee or callee-return claim.
    reverse=defaultdict(list)
    for p,(dst,_) in visited.items():
        for d in dst: reverse[d].append(p)
    pending=list(returns); backed=set()
    while pending:
        p=pending.pop()
        if p in backed: continue
        backed.add(p);pending.extend(reverse[p])
    need(backed==eligible,'no static route to an ordinary RET')
    return visited


def intervals(sites):
    merged=[]
    for s in sorted(sites,key=lambda s:s.pc):
        if merged and merged[-1][1]==s.pc: merged[-1]=(merged[-1][0],s.pc+s.n)
        else:
            need(not merged or merged[-1][1]<s.pc,'overlap/offcut site');merged.append((s.pc,s.pc+s.n))
    return merged


def format_ranges(spans):
    return ';'.join(f'{a:08x}-{b-1:08x}' for a,b in spans)


def parse_approval(b, proposed):
    need(b.endswith(b'\n') and b'\r' not in b,'approval must use LF')
    lines=[tuple(x.split('\t')) for x in b.decode('ascii').splitlines()]
    need(lines and lines[0]==HEADER,'approval schema')
    ok={v[0]:v for v in proposed}; sel={}; prev=-1
    for r in lines[1:]:
        need(r and ok.get(r[0])==r,'unknown, clipped, merged, misbound or held proposal')
        e=int(r[0],16); need(e>prev,'approval order/duplicate'); sel[e]=r; prev=e
    need(packed(HEADER,sel.values())==b,'noncanonical approval');return sel


def site_scan(img, ir, idx, banddata, widths, ledger, sources, wanted, extra):
    sites={}; refs=[]; raw_direct=opaque=decoded=width_off=site_count=comp=0
    tile_hash=hashlib.sha256(); tile_head=struct.Struct('<II'); fip_reads=fip_writes=0
    base_iter=io.BytesIO(ledger); need(next(base_iter).rstrip(b'\r\n')==SITE_HEAD,'W38 sites schema')
    addr_register=(0x10ac,0x10b0); previous=img.start
    for band in rows(banddata):
        va=int(band['band_va'],16); size=int(band['compressed_bytes']); nwidth=int(band['widths_bytes']); chunk=ir[comp:comp+size]; comp+=size
        need(int(band['file_offset'])==comp-size and int(band['widths_offset'])==width_off and sha(chunk)==idx['bands'][f'0x{va:08x}'],'indexed band pin')
        data=gzip.decompress(chunk); count=bytes_=ops_=nsel=0
        for line in io.BytesIO(data):
            pc,n,m,ops=json.loads(line); fields=next(base_iter).rstrip(b'\r\n').split(b'\t')
            need(len(fields)==8 and 1<=n<=15 and int(fields[0],16)==pc and int(fields[1])==n and len(ops)==int(fields[2]) and fields[4].decode()==m and pc&~65535==va and previous<=pc<=img.start+img.size-n,'all-row identity/order')
            previous=pc+n; target=int(fields[6],16) if fields[6] else None
            hit=pc in wanted or pc in sources or pc in extra
            # Selector slices are annotations only. No operation is interpreted.
            nw=line.count(b'["space",'); w=widths[width_off+nsel:width_off+nsel+nw] if hit else None; nsel+=nw
            raw=img.code(pc,n); tile_hash.update(tile_head.pack(pc,n));tile_hash.update(raw)
            if hit: sites[pc]=Site(pc,n,m,ops,fields[3].decode(),fields[5].decode(),target,fields[7].decode(),raw,sha(line),w)
            if target in wanted: refs.append(('ledger-target',pc,target,''))
            if m in ('JMP','CALL') or m in JCC:
                v=relative(raw,m,pc)
                if v is not None:
                    raw_direct+=1
                    if v in wanted: refs.append(('signed-transfer',pc,v,''))
            for oi,(op,out,ins) in enumerate(ops):
                if out and out[0]=='register' and out[1]<addr_register[1] and addr_register[0]<out[1]+out[2]: fip_writes+=1
                if out and out[0] in ('ram','const') and out[1] in wanted: refs.append(('typed-output',pc,out[1],str(oi)))
                for ai,arg in enumerate(ins):
                    space,v,sz=arg
                    if space=='register' and v<addr_register[1] and addr_register[0]<v+sz:
                        fip_reads+=1
                        if hit: refs.append(('FIP-read',pc,pc,str(oi)))
                    if space not in ('ram','const') or v not in wanted: continue
                    typ='typed-value'
                    if op in DIRECT and ai==0 and arg==['ram',v,4]: typ='typed-transfer'
                    elif m=='CALL' and op=='STORE' and out is None and ins==[['space','ram',0],REG,['const',pc+n,4]] and ai==2: typ='typed-resume'
                    elif m=='PUSH' and pc in sources and op=='COPY' and ins==[['const',sources[pc],4]] and ai==0: typ='typed-registration'
                    elif op=='COPY' and out==FIP and ins==[['const',pc,4]] and ai==0 and m in ('FLD','FSTP'): typ='typed-FIP-self'
                    refs.append((typ,pc,v,f'{oi}:{ai}'))
            bytes_+=n;ops_+=len(ops);count+=1
        need((count,bytes_,ops_,nsel)==tuple(int(band[k]) for k in ('instructions','decoded_bytes','ops','widths_bytes')),'per-band totals'); site_count+=count;decoded+=bytes_;opaque+=ops_;width_off+=nsel
    need(next(base_iter,None) is None and len(ir)==comp and len(widths)==width_off and (site_count,decoded,opaque,width_off)==(1422697,4409493,6214283,920218),'all-row totals')
    return sites,refs,dict(sites=site_count,decoded_bytes=decoded,opaque_ops=opaque,selector_widths=width_off,raw_transfers=raw_direct,all_tile_va_size_bytes_sha256=tile_hash.hexdigest(),all_typed_fip_read_nodes=fip_reads,all_typed_fip_write_nodes=fip_writes)


def fip_witness(s,base,cat,index):
    # Narrower than 'self': original scoped memory form, one typed occurrence, sealed emitter/observer, no new behavior.
    patterns={'FLD':('d90424','fld_m32',0,11,10),'FSTP':('d91c24','fstp_m32',0,1,2)}
    enc,form,fip,conv,mem=patterns[s.m]
    need(s.raw.hex()==enc and s.ops[fip]==['COPY',FIP,[['const',s.pc,4]]] and s.k=='native','FIP raw/form/copy')
    band=f'bands/{s.pc&~65535:08x}.cpp'; text=pinned(base/band,cat['files'][band]).decode('ascii')
    match=re.search(rf'^case {hex(s.pc)}:\n// guest {hex(s.pc)} size=3 ops={len(s.ops)} kind=native\n(op_{s.m}_[a-f0-9]+)\(m,{hex(s.pc)},0x0u\);$',text,re.M)
    need(match,'sealed original FIP site has changed'); helper=match[1]
    expected=(f'void {helper}(Client& m,u32 pc,Word p0) {{\n    Step s(m,pc,3);\n    const Status status=m.x87.with_memory(m.ram).{form}(Insn{{pc,3}},{fip},{conv},{mem},u32(p0+s.reg(16,4)));\n    if(status!=Status::ok) throw Fault{{Stop::unsupported,pc,status}};\n    s.retire();\n}}').encode()
    count=sum(pinned(base/k,v).count(expected) for k,v in cat['files'].items() if k.startswith('operations/') and k.endswith('.cpp'))
    need(count==1,'FIP helper body not unique/exact')
    files={'tools/lift/whole/x87_shapes.py':b"cur.eat('COPY', FIP, imm(va))",'tools/lift/whole/boot.py':b"str(plan.fip_op)",'tools/lift/whole/x87_unit.hpp':b'unit_.fip_ = fip.va;\n            unit_.fip_site_ = fip;'}
    for path,anchor in files.items():
        b=pinned(base.parent/'source'/path,index['source_snapshot'][path]); need(anchor in b,'FIP observer anchor absent')
    return helper


def postcheck(post,omap,oh,original,sel,by_pc,base_sites,base_functions,provenance):
    new=pinned(omap,oh); oldrows=list(rows(original)); nr=list(rows(new)); keyed={int(v['entry_va'],16):v for v in nr}; old={int(v['entry_va'],16):v for v in oldrows}
    need(len(keyed)==len(nr) and list(keyed)==sorted(keyed) and keyed.keys()==old.keys()|sel.keys(),'post owner set/order')
    for p,v in old.items(): need(keyed[p]==v,'existing owner changed')
    for e,r in sel.items():
        v=keyed[e]; need((v['entry_va'],v['inclusive_ranges'],v['thunk'],v['name'],v['name_source'])==(f'{e:08x}',r[5],'0',f'FUN_{e:08x}','DEFAULT') and int(v['body_byte_count'])==sum(int(b,16)-int(a,16)+1 for a,b in (pair.split('-') for pair in r[5].split(';'))),'post geometry/count/entry/default symbol')
    cat=json.loads((post/'generated.json').read_bytes()); need(cat['inputs']['functions']==oh,'post ownership pin')
    need(all(cat['inputs'][k]==v for k,v in provenance.items()),'post image/listing provenance')
    data=pinned(post/'sites.tsv',cat['files']['sites.tsv']); a=io.BytesIO(base_sites); b=io.BytesIO(data)
    need(next(a)==next(b),'post sites schema'); diffs=0; totals={e:[0,0,0] for e in sel}
    for line in a:
        oldf=line.rstrip(b'\r\n').split(b'\t'); f=next(b).rstrip(b'\r\n').split(b'\t'); p=int(oldf[0],16); e=by_pc.get(p)
        if e not in sel:
            need(f==oldf,'unapproved post site delta');continue
        need(not oldf[3] and f[3]==hex(e).encode() and oldf[:3]==f[:3] and oldf[4]==f[4] and oldf[6]==f[6],'post identity/ownership')
        if oldf[5:8:2]==[b'stop',b'call-unowned-resume']:
            need((f[5],f[7])==(b'call',b''),'new owner ordinary call classification')
        else: need(f[5:]==oldf[5:],'nonordinary site permission change')
        totals[e][0]+=1;totals[e][1]+=int(f[2]);totals[e][2]+=int(f[5]==b'stop');diffs+=1
    need(next(b,None) is None,'post additional rows')
    oldfun={int(v['entry_va'],16):v for v in rows(base_functions)}
    fun=pinned(post/'functions.tsv',cat['files']['functions.tsv']); fr=list(rows(fun)); ff={int(v['entry_va'],16):v for v in fr}
    need(len(fr)==len(ff) and list(ff)==list(keyed) and all(ff[k]==v for k,v in oldfun.items()),'generated functions previous owners/order')
    for e,(n,ops,stops) in totals.items():
        need(ff[e]==keyed[e]|{'instructions':str(n),'ops':str(ops),'stops':str(stops)},'generated nonminimum function geometry/totals')
    return {'sites_assigned':diffs,'owners':len(nr),'owner_sha':oh,'post_sites_sha':sha(data),'post_functions_sha':sha(fun)}


def run(args):
    root=args.root.resolve(); base=root/args.baseline
    need((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha)==BASE,'wrong external baseline pins')
    approval=pinned(root/args.approved,args.approved_sha)
    need(not any((args.post,args.owners,args.owners_sha)) or all((args.post,args.owners,args.owners_sha)),'post/owners/owners-sha required together')
    raw={k:pinned(root/k,v) for k,v in PINS.items()}; img=Image(raw[IMAGE]); ledger=pinned(base/'sites.tsv',BASE[0]); cat=json.loads(pinned(base/'generated.json',BASE[1])); index=json.loads(pinned(base.parent/'INDEX.json',BASE[2]))
    need(index['integrity']['generated/sites.tsv']==BASE[0] and index['integrity']['generated/generated.json']==BASE[1] and cat['files']['sites.tsv']==BASE[0] and cat['inputs']['functions']==PINS[W22+'functions.tsv'],'baseline provenance')
    idx=json.loads(raw[W22+'indexed/index.json']); ir={k:pinned(root/W22/'indexed'/k,v) for k,v in idx['artifacts'].items()}
    repair=json.loads(raw[W22+'repair.json']); need(idx['sha256']==PINS[IMAGE] and idx['export']==repair['export'] and repair['functions_sha256']==PINS[W22+'functions.tsv'] and cat['inputs']['listing']==idx['artifacts'][IR],'W22 lineage')
    regrows=list(rows(ir[IR+'.registers.tsv']));need([r['name'] for r in regrows if (int(r['offset'],16),int(r['bytes']))==tuple(FIP[1:])]==['FPUInstructionPointer'],'FIP name pin')
    owners={int(r['entry_va'],16):r for r in rows(raw[W22+'functions.tsv'])}; need(len(owners)==repair['internal_entries'],'owner census')
    bindings={}; sources={}; wanted={}; destinations={}; labels=list(rows(raw[W39])); w1rows=list(rows(raw[W1]))
    for r in w1rows:
        if r['module']!='BigWorld' or r['kind']!='method' or r['member'] not in SCOPE.values(): continue
        e=int(r['target_va'],16); need(SCOPE.get(e)==r['member'] and e not in bindings,'W1 ambiguity'); bindings[e]=r
        need(r['name_source']=='literal' and img.word(int(r['crt_slot_va'],16))==int(r['registration_va'],16),'literal binding and CRT word')
        need(sum(x['source']=='exports' and x['role']=='method' and x['scope']=='BigWorld' and x['name']==r['member'] and x['target']==hex(e) and x['witness']==r['registration_va'] for x in labels)==1,'W39 identity')
        pre=img.code(e,9); need(pre[0]==0x8b and pre[1]&0xc7==0x44 and pre[2:5]==b'\x24\x08\xe9','original MOV/JMP template')
        dest=relative(pre[4:],'JMP',e+4); need(dest is not None and dest<e and dest%16==e%16==0,'aligned lower anchor'); destinations[e]=dest
        sources[int(r['registration_va'],16)]=e
        for a in range(dest-16,e+9+16): need(a not in wanted,'overlapping scoped envelopes');wanted[a]=e
    need(set(bindings)==set(SCOPE) and len(sources)==len(SCOPE),'missing W1 identity or reused root')
    windows=relative_windows(img,wanted)
    # Up to 15-byte instructions: include boundary just before each exact-pattern hit.
    extra={p for src,_,_,_ in windows for p in range(src-14,src+1)}
    sites,refs,total=site_scan(img,ir[IR],idx,ir[IR+'.tsv'],ir[IR+'.widths'],ledger,sources,wanted,extra)
    switches=list(rows(pinned(base/'switches.tsv',cat['files']['switches.tsv'])))
    for sw in switches:
        pc=int(sw['pc'],16)
        for field in ('owner','cmp','ja','default','table','targets'):
            for target in sw[field].split(','):
                value=int(target,16)
                if value in wanted: refs.append(('sealed-switch-'+field,pc,value,''))
    total['sealed_switches']=len(switches)
    u=struct.Struct('<I'); literals=defaultdict(list)
    for off in range(len(img.b)-3):
        val=u.unpack_from(img.b,off)[0]
        if val in wanted: literals[wanted[val]].append((off,val))
    total['raw_le32_windows']=len(img.b)-3
    evidence=[]; allrefs=[]; fences=[]; census=[]; proposed=[]; rejected=[]; by_pc={}; fields=[]
    gaps=list(rows(pinned(base/'gaps.tsv',cat['files']['gaps.tsv']))); gapmap={(int(r['start'],16),int(r['end_exclusive'],16)):r['sha256'] for r in gaps}
    for e in sorted(bindings):
        d=destinations[e]; r=bindings[e]; root_pc=int(r['registration_va'],16); hi=e+9
        a=sites[e]; b=sites[e+4]; rr=sites[root_pc]; mod=(a.raw[1]>>3)&7
        need(a.m=='MOV' and a.n==4 and len(a.ops)==3 and a.ops[0][0]=='INT_ADD' and a.ops[0][2]==[['const',8,4],REG] and a.ops[1][0]=='LOAD' and a.ops[1][2]==[['space','ram',0],a.ops[0][1]] and a.ops[2]==['COPY',['register',4*mod,4],[a.ops[1][1]]] and a.widths==b'\x04' and b.m=='JMP' and b.direct('BRANCH') and b.target==d and b.n==5,'entry byte/typed proof')
        need(rr.m=='PUSH' and rr.owner==hex(root_pc) and rr.raw==b'\x68'+e.to_bytes(4,'little') and rr.ops[0][0]=='COPY' and rr.ops[0][2]==[['const',e,4]],'registration field')
        group={p for p in sites if d<=p<hi}; need(all(not sites[p].owner and p+sites[p].n<=hi for p in group),'W38 ownerless tile')
        reached=closure(e,group,lambda p:steps(sites[p],owners)); sp=intervals(sites[p] for p in group)
        need(sp[0][0]==d and sp[-1][1]==hi and e>d,'entry, not minimum')
        preceding=max(p for p in sites if d-16<=p<d); s=sites[preceding]; end=preceding+s.n
        need(end<=d and (s.ret() or (s.m=='JMP' and s.direct('BRANCH'))),'preceding direct terminal')
        nxt=min(q for q in sites if hi<=q<hi+16); need(nxt%16==0 and nxt>hi,'next distinct listed boundary')
        gaps_e=[(end,d),(hi,nxt)]+[(sp[i][1],sp[i+1][0]) for i in range(len(sp)-1)]
        context=range(end,nxt); bytes_set={i for p in group for i in range(p,p+sites[p].n)}
        for on in owners.values():
            for pair in on['inclusive_ranges'].split(';'):
                first,last=(int(x,16) for x in pair.split('-'));need(last<end or first>=nxt,'prior owned byte in body/fence')
        for l,h in gaps_e:
            if h==l: continue
            gap=img.code(l,h-l); need(h-l<=15 and gapmap.get((l,h))==sha(gap),'unlisted gap extent/digest')
            if (l,h) in ((end,d),(hi,nxt)): need(gap==b'\xcc'*(h-l),'external padding')
            fences.append((hex(e),hex(l),hex(h),gap.hex(),sha(gap), 'external-before' if h==d else ('external-after' if l==hi else 'internal-unlisted')))
        for pc in sorted(group):
            s=sites[pc]; dst,kind=reached[pc]; by_pc[pc]=e
            evidence.append((hex(e),hex(pc),s.n,s.raw.hex(),s.m,len(s.ops),s.widths.hex(),s.line_sha,s.owner,s.k,'' if s.target is None else hex(s.target),s.why,kind,','.join(map(hex,dst))))
        why=[]
        # Check all (not just scope-filtered) signed name references. A spelling cannot introduce a second entry.
        for source,records,keys in (('W39',labels,('target','witness')),('W1',w1rows,('target_va','registration_va','crt_slot_va','registrar_va','tp_new'))):
            for lineno,nr in enumerate(records,2):
                for key in keys:
                    text=nr[key]
                    if not text.startswith('0x') or (value:=int(text,16)) not in context: continue
                    same=(key=='target' and value==e and nr.get('source')=='exports' and nr['role']=='method' and nr['scope']=='BigWorld' and nr['name']==r['member'] and nr['witness']==r['registration_va']) or (key=='target_va' and nr==r)
                    role='registered-name-only' if same else 'reject-named-alias'
                    allrefs.append((hex(e),source+'-'+key,f'line:{lineno}',hex(value),'signed catalog',role))
                    if not same: why.append(f'{source}-{key}@{lineno}->{value:#x}')
        for src,target,pattern,width in windows:
            if target not in context: continue
            overlap=[sites[p] for p in range(src-14,src+1) if p in sites and p+sites[p].n>src]
            need(len(overlap)<=1,'overlapping source tiles')
            if not overlap: role='unlisted-pattern/hold'; src_tile=''
            else:
                o=overlap[0]; src_tile=f'{o.m}@{hex(o.pc)}+{src-o.pc}'
                if src!=o.pc: role='nonboundary-byte-pattern'
                elif o.raw!=pattern or not o.direct('BRANCH' if o.m=='JMP' else ('CALL' if o.m=='CALL' else 'CBRANCH')): role='unconfirmed-prefix/hold'
                elif o.target!=target or src not in group or target not in reached[src][0]: role='exterior-or-offcut-transfer/hold'
                else: role='internal-edge'
            fields.append((hex(e),hex(src),src_tile,pattern.hex(),width,hex(target),'inside' if src in context else 'exterior',role))
            if role.endswith('/hold'):why.append(f'{role}:{src:#x}->{target:#x}')
        for typ,src,v,which in refs:
            if v not in context: continue
            role='reject'
            if typ in ('ledger-target','signed-transfer','typed-transfer') and src in group and v in reached[src][0] and v in group: role='internal-edge'
            elif typ=='typed-resume' and src in group and v==src+sites[src].n and v in group: role='conditional-call-continuation'
            elif typ=='typed-registration' and src==root_pc and v==e: role='registered-wrapper-only'
            elif typ=='typed-FIP-self' and src==v and src in group and total['all_typed_fip_read_nodes']==0: role='sealed-fip:'+fip_witness(sites[src],base,cat,index)
            if role=='reject':why.append(f'{typ}:{src:#x}->{v:#x}')
            allrefs.append((hex(e),typ,hex(src),hex(v),which,role))
        for off,val in literals[e]:
            if val not in context: continue
            sec,va=img.locate(off); role='registration-imm32' if va==root_pc+1 and val==e and sec=='.text' else ('reject-interior' if val in bytes_set else 'reject-fence')
            if role.startswith('reject'): why.append(f'raw-{sec}:{off:#x}->{val:#x}')
            tile=next((p for p in group if p<=val<p+sites[p].n),None)
            location='unlisted' if tile is None else (f'{sites[tile].m}@{tile:#x}+{val-tile}')
            allrefs.append((hex(e),'LE32@file',hex(off),hex(val),sec+(':'+hex(va) if va is not None else '')+' -> '+location,role))
        for pc,(_,k) in sorted(reached.items()):
            if k=='if-indirect-returns/HELD': why.append(f'indirect-call:{pc:#x}')
        row=(hex(e),r['member'],hex(root_pc),hex(int(r['crt_slot_va'],16)),hex(d),format_ranges(sp)); nbytes=sum(h-l for l,h in sp)
        if why:rejected.append((*row,';'.join(why)))
        else:proposed.append(row)
        census.append((*row,('hold' if why else 'geometry-only'),len(group),nbytes,sum(len(sites[p].ops) for p in group),','.join(hex(p) for p in sorted(group) if reached[p][1]=='return'),hex(preceding),hex(nxt)))
    selected=parse_approval(approval,proposed)
    result={'scope':'owner geometry only; no invocation, callee completion or approval','survey':total,'proposed':len(proposed),'held':len(rejected),'approved_subset':list(map(hex,selected))}
    if args.post:
        result['post']=postcheck(root/args.post,root/args.owners,args.owners_sha,raw[W22+'functions.tsv'],selected,by_pc,ledger,pinned(base/'functions.tsv',cat['files']['functions.tsv']),{k:cat['inputs'][k] for k in ('client','listing')})
    if args.record:
        out=Path(__file__).resolve().parent
        tables={'proposed.tsv':(HEADER,proposed),'held.tsv':((*HEADER,'refusals'),rejected),'census.tsv':((*HEADER,'disposition','instructions','bytes','ops','returns','preceding_terminal','following_listed'),census),'tiles.tsv':(('entry','pc','size','pe_bytes','mnemonic','opaque_ops','selector_widths','listing_line_sha256','prior_owner','prior_kind','target','prior_reason','boundary','local_successors'),evidence),'references.tsv':(('entry','source_kind','source_pc_or_file_offset','value','field','decision'),allrefs),'fences.tsv':(('entry','low','end_exclusive','pe_bytes','sha256','role'),fences)}
        tables['relative_windows.tsv']=(('entry','source','source_within_listed_tile','raw_pattern','displacement_width','value','source_region','decision'),fields)
        for name,(h,v) in tables.items(): (out/name).write_bytes(packed(h,v))
        (out/'receipt.json').write_bytes((json.dumps(result,sort_keys=True,indent=2)+'\n').encode('ascii'))
    return result


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root',type=Path,required=True);p.add_argument('--baseline',type=Path,required=True)
    for k in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','approved-sha'):p.add_argument('--'+k,required=True)
    p.add_argument('--approved',type=Path,required=True); p.add_argument('--post',type=Path);p.add_argument('--owners',type=Path);p.add_argument('--owners-sha');p.add_argument('--record',action='store_true',help='write advisory evidence next to this verifier; never create an approval')
    print(json.dumps(run(p.parse_args()),sort_keys=True))


if __name__=='__main__':
    try: main()
    except (ValueError,KeyError,OSError,StopIteration,IndexError,TypeError) as exc:
        print('REFUSED:',str(exc) or type(exc).__name__,file=sys.stderr);sys.exit(2)
