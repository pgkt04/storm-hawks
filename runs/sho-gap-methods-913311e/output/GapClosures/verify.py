"""Independent W42 static geometry/typed-control audit. No guest operations are interpreted."""
import argparse
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
import csv
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct

ROOT = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
OUT = Path(__file__).resolve().parent
W42 = 'sho-gap-methods-913311e'
W40 = 'sho-backward-methods-913311e'
W41 = 'sho-player-method-913311e'
OWNER = {W40: 'fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954', W41: '662ed88b2f23a4bd029f3ca6bdf38c6ff73d803d1e8c41dbb8cec33de142f25c'}
SITES = {W40: 'b32c859c59916e5f642e55587b90a016b1d2eb92be93938f87d20bb60d53394d', W41: '237e1e27739d36c1288f166431385734750bfc8f334f0e14bbfbedad79cf4915'}
LINEAGE = {W40: ('83192b725c8da3ad34465d1c73b8f8bd74b31e4dbbd6be28651b13cd9639a356','096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66'), W41: ('6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb','3ce58333612445f60d97e7669cd93460340bbccbfcbd595a68393218dc2aa068')}
W39 = 'sho-source-labels-913311e'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
LOCATIONS = '185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a'
HASH = {'image':'9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
        'trial/index.json':'91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
        'trial/packets.jsonl':'6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed',
        'seeds.tsv':'77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f',
        'gaps.tsv':'2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87',
        'sho.text.jsonl.gz':'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
        'sho.text.jsonl.gz.tsv':'5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
        'sho.text.jsonl.gz.registers.tsv':'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
        'sho.text.jsonl.gz.widths':'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'}
CTRL = {'BRANCH', 'CBRANCH', 'CALL', 'CALLIND', 'BRANCHIND', 'CALLOTHER', 'RETURN'}
DATA = set('COPY INT_AND INT_EQUAL INT_ADD STORE INT_SUB LOAD INT_SLESS POPCOUNT INT_CARRY INT_SCARRY INT_XOR BOOL_NEGATE INT_LESS INT_SBORROW FLOAT2FLOAT INT_MULT BOOL_OR INT_OR INT_NOTEQUAL FLOAT_MULT INT_SEXT INT_LEFT SUBPIECE FLOAT_ADD FLOAT_NAN INT_ZEXT FLOAT_EQUAL FLOAT_LESS INT2FLOAT BOOL_AND'.split())
STRAIGHT = set('PUSH MOV ADD POP LEA TEST XOR MOVSS CMP SUB FSTP FLD XORPS MULSS MOVAPS ADDSS AND SHL IMUL COMISS OR MOVZX FLDZ FST SETNZ SETZ'.split())
SINGLE = set('COPY POPCOUNT BOOL_NEGATE FLOAT2FLOAT INT_SEXT FLOAT_NAN INT_ZEXT INT2FLOAT'.split())
COND = {v:i for i,v in enumerate(('JO','JNO','JC','JNC','JZ','JNZ','JBE','JA','JS','JNS','JP','JNP','JL','JGE','JLE','JG'))}
RAM = ['space','ram',0]
ESP,EIP,FIP = (['register',x,4] for x in (16,644,4268))
FOUR = ['const',4,4]
HEADER = b'entry\tranges\n'


def need(ok, msg):
    if not ok: raise ValueError(msg)


def digest(b): return hashlib.sha256(b).hexdigest()


def pin(path, expected):
    with path.open('rb') as f: need(hashlib.file_digest(f,'sha256').hexdigest() == expected, f'wrong digest: {path}')
    return path


def tsv(path):
    with path.open('r',encoding='ascii',newline='') as f: yield from csv.DictReader(f,delimiter='\t')


def asbytes(obj): return (json.dumps(obj,ensure_ascii=True,separators=(',',':'))+'\n').encode('ascii')


def tab(header, rows):
    return ('\t'.join(header)+'\n'+''.join('\t'.join(map(str,r))+'\n' for r in rows)).encode('ascii')


def compact(spans):
    """Return the exact union, rejecting duplicates or overlaps rather than hiding them."""
    out=[]
    for a,b in sorted(spans):
        need(type(a) is int and type(b) is int and a<b and (not out or a>=out[-1][1]),'overlapping/invalid range')
        if out and a==out[-1][1]: out[-1]=(out[-1][0],b)
        else: out.append((a,b))
    return tuple(out)


def fmt(spans): return ';'.join(f'{a:08x}-{b-1:08x}' for a,b in spans)


def residual(gap, spans):
    a,b=gap; keep=[]; cursor=a
    for x,y in compact(spans):
        need(cursor<=x<y<=b,'insertion outside original gap')
        if cursor<x: keep.append((cursor,x))
        cursor=y
    if cursor<b: keep.append((cursor,b))
    return keep


def selected(raw, expected, ceiling):
    need(digest(raw)==expected and raw.startswith(HEADER),'selection seal/header')
    rest=raw[len(HEADER):]; out=[]; prev=-1
    for line in rest.splitlines(keepends=True):
        m=re.fullmatch(rb'(0x[0-9a-f]+)\t([0-9a-f]{8}-[0-9a-f]{8}(?:;[0-9a-f]{8}-[0-9a-f]{8})*)\n',line)
        need(m,'bad selection grammar'); e=int(m[1],16)
        need(hex(e).encode()==m[1] and prev<e and e in ceiling and m[2].decode()==fmt(ceiling[e]),'selection outside exact ordered ceiling')
        prev=e; out.append(e)
    return out


class PEMapping:
    def __init__(self, raw):
        nt,=struct.unpack_from('<I',raw,60); need(raw[:2]==b'MZ' and raw[nt:nt+4]==b'PE\0\0','PE headers')
        n,opt=struct.unpack_from('<H12xH',raw,nt+6); need(struct.unpack_from('<H',raw,nt+24)==(0x10b,),'not PE32')
        self.base,=struct.unpack_from('<I',raw,nt+52); self.raw=raw; self.sections=[]
        for i in range(n):
            name,vsize,rva,rsize,off=struct.unpack_from('<8sIIII',raw,nt+24+opt+40*i)
            need(off+rsize<=len(raw),'raw section overrun'); self.sections.append((self.base+rva,self.base+rva+min(vsize,rsize),off,name.rstrip(b'\0')))
    def at(self, va, size, scope=None):
        hit=[(a,o) for a,b,o,n in self.sections if a<=va<va+size<=b and (scope is None or scope==n)]
        need(len(hit)==1,'unmapped/ambiguous PE slice'); a,o=hit[0]; return memoryview(self.raw)[o+va-a:o+va-a+size]


def typed_listing(row, selectors, regs):
    pc,sz,m,ops=row
    need(type(pc) is int and type(sz) is int and 1<=sz<=15 and type(m) is str and re.fullmatch(r'[A-Z0-9_.]+',m) and type(ops) is list and ops,'listing transport')
    widths=iter(selectors)
    for op,out,args in ops:
        need(op in DATA|CTRL and type(args) is list,'unreviewed typed op')
        need((out is None)==(op in CTRL or op=='STORE'),'invalid typed output')
        nargs=3 if op=='STORE' else 2 if op=='CBRANCH' or (op in DATA and op not in SINGLE) else 1
        need(len(args)==nargs,'invalid typed input count')
        if op in ('LOAD','STORE'):
            need(len(args)==(2 if op=='LOAD' else 3) and args[0]==RAM and type(args[0][2]) is int and (out is None)==(op=='STORE'),'memory-space selector')
            n=next(widths,0); need(1<=n<=8 and 417 < 1<<(8*n),'wrong number/unrepresentable selector')
        for j,x in enumerate([out,*args]):
            if j==0 and x is None: continue
            if j==1 and op in ('LOAD','STORE'): continue
            need(type(x) is list and len(x)==3 and x[0] in ('unique','register','ram','const') and type(x[1]) is int and 0<=x[1]<1<<64 and type(x[2]) is int and x[2]>0,'varnode transport')
            if x[0]=='register': need((x[1],x[2]) in regs,'unknown register/width')
            if x[0]=='ram': need(x[1]<1<<32 and x[2]==4,'invalid RAM VA width')
    need(next(widths,None) is None,'spare selector')


def literal_rel(pc, size, form, target, raw):
    k=size
    if form=='CALL' and k==5: prefix=b'\xe8'
    elif form=='JMP' and k in (2,5): prefix=b'\xeb' if k==2 else b'\xe9'
    elif form in COND and k in (2,6): prefix=bytes([0x70+COND[form]]) if k==2 else bytes([0x0f,0x80+COND[form]])
    else:return False
    width=k-len(prefix); field=(target-pc-size); lim=1<<(8*width-1)
    return -lim<=field<lim and raw==prefix+field.to_bytes(width,'little',signed=True)


def classify(row, raw, widths):
    """Project only explicitly typed control/continuation identities; never evaluate a condition or op."""
    pc,sz,m,ops=row; resume=pc+sz
    ctl=[(i,op,out,ins) for i,(op,out,ins) in enumerate(ops) if op in CTRL]
    if not ctl: return ('step',None) if m in STRAIGHT else ('unknown-shape',None)
    if len(ctl)!=1 or ctl[0][0]!=len(ops)-1 or ctl[0][2] is not None:
        # Preserve the signed two targets as observations, not a grant to implement a compound.
        if m=='MOVSD.REP' and raw==b'\xf3\xa5' and widths==b'\x04\x04' and [(i,n,o,ins[0]) for i,n,o,ins in ctl]==[(1,'CBRANCH',None,['ram',resume,4]),(len(ops)-1,'BRANCH',None,['ram',pc,4])]: return 'repeat-pair',pc
        return 'unknown-control',None
    _,op,_,a=ctl[0]
    if op in ('CALLIND','BRANCHIND','CALLOTHER'): return 'held-'+op,None
    if op=='RETURN':
        seq=[['LOAD',EIP,[RAM,ESP]],['INT_ADD',ESP,[ESP,FOUR]]]
        if raw[:1]==b'\xc2' and sz==3: seq.append(['INT_ADD',ESP,[ESP,['const',int.from_bytes(raw[1:],'little'),4]]])
        elif raw not in (b'\xc3',b'\xf3\xc3'):return 'unknown-return',None
        return ('ret',None) if m=='RET' and widths==b'\x08' and ops==seq+[['RETURN',None,[EIP]]] else ('unknown-return',None)
    if not a or a[0][0]!='ram' or a[0][2]!=4: return 'unknown-target',None
    target=a[0][1]; want={'CALL':'CALL','JMP':'BRANCH'}.get(m,'CBRANCH' if m in COND else '')
    if op!=want or not literal_rel(pc,sz,m,target,raw): return 'unknown-transfer',target
    if op=='CALL':
        seq=[['INT_SUB',ESP,[ESP,FOUR]],['STORE',None,[RAM,ESP,['const',resume,4]]],['CALL',None,[['ram',target,4]]]]
        return ('call',target) if ops==seq and widths==b'\x08' else ('unknown-call',target)
    if widths or (op=='BRANCH' and (len(ops)!=1 or len(a)!=1)) or (op=='CBRANCH' and (len(a)!=2 or a[1][0] not in ('register','unique') or a[1][2]!=1)):return 'unknown-branch',target
    return ('jump' if op=='BRANCH' else 'fork',target)


def walk(starts, successors):
    todo=list(starts); seen=set()
    while todo:
        a=todo.pop()
        if a in seen:continue
        seen.add(a); todo.extend(successors.get(a,()))
    return seen


def graph(entry, records, old):
    adj={}; reverse=defaultdict(set); reasons=defaultdict(list); marks=[]; exits=set(); returns=set()
    for pc,(size,kind,t) in records.items():
        cont=pc+size; after=[]; dest=''; exit_here=False
        if kind in ('step','fork','call','repeat-pair'):after.append(cont)
        if kind in ('jump','fork'):
            if t in records:after.append(t); dest='local-boundary'
            elif kind=='jump' and old.get(t)=='ordinary':
                dest='ordinary-old-tail'; exit_here=True;reasons['cross-owner-tail-not-local-closure'].append(pc)
            else:dest=old.get(t,'not-old-entry'); reasons['bad-'+kind+'-target'].append(pc)
        elif kind=='call':
            dest=old.get(t,'not-old-entry')
            if dest!='ordinary':reasons['direct-call-'+dest].append(pc)
        elif kind=='repeat-pair': after.append(pc); dest='compound-self-and-next'
        elif kind=='ret': exits.add(pc); returns.add(pc)
        elif kind!='step':reasons[kind].append(pc)
        if exit_here:exits.add(pc)
        for v in after:
            if v not in records: reasons['missing-local-boundary'].append(pc)
            else:reverse[v].add(pc)
        adj[pc]=set(after)&records.keys()
        if kind!='step':marks.append((hex(entry),hex(pc),kind,hex(t) if t is not None else '',dest,','.join(hex(x) for x in sorted(adj[pc]))))
    reachable=walk((entry,),adj)&records.keys(); to_end=walk(exits,reverse); to_ret=walk(returns,reverse)
    if missing:=records.keys()-reachable: reasons['unreachable'].extend(sorted(missing))
    if missing:=records.keys()-to_end: reasons['no-route-to-ret-or-exact-tail'].extend(sorted(missing))
    return reasons,marks,(len(reachable),len(to_ret),len(to_end))


def fence_rows(directory, gaps):
    """Read original signed members in the 64-KiB bands of the selected gaps and their neighbors."""
    full=directory/'sho.text.jsonl.gz'; interval=sorted(gaps); starts=[a for a,b in interval]; lb={}; rb={}; count=0
    wanted={n for a,b in interval for n in range((a-15)>>16,(b>>16)+1)}; widths=pin(directory/(full.name+'.widths'),HASH[full.name+'.widths']); wsize=widths.stat().st_size
    with pin(full,HASH[full.name]).open('rb') as f:
        for row in tsv(pin(directory/(full.name+'.tsv'),HASH[full.name+'.tsv'])):
            band=int(row['band_va'],16)>>16
            if band not in wanted:continue
            need(0<=int(row['widths_offset'])<=int(row['widths_offset'])+int(row['widths_bytes'])<=wsize,'band width envelope')
            f.seek(int(row['file_offset'])); block=f.read(int(row['compressed_bytes'])); n=0; decoded=0
            with gzip.GzipFile(fileobj=io.BytesIO(block)) as gz:
                for line in gz:
                    j=line.index(b','); k=line.index(b',',j+1); pc=int(line[1:j]); sz=int(line[j+1:k]); n+=1; decoded+=sz
                    ix=bisect_left(starts,pc+sz)
                    if ix and interval[ix-1][1]>pc:raise ValueError('existing listing touches gap')
                    if ix<len(starts) and pc+sz==starts[ix]:lb[interval[ix]]=json.loads(line)
                    if ix and pc==interval[ix-1][1]:rb[interval[ix-1]]=json.loads(line)
            need(n==int(row['instructions']) and decoded==int(row['decoded_bytes']),'signed band counts'); count+=n
    need(lb.keys()==gaps and rb.keys()==gaps,'missing exact left/right listing boundary')
    return lb,rb,count,len(wanted)


def predecessor_type(row):
    _,_,m,ops=row
    if not ops:return 'potential-fallthrough'
    if m=='RET' and ops[-1]==['RETURN',None,[EIP]]:return 'return'
    if m=='JMP' and ops[-1][0] in ('BRANCH','BRANCHIND'):return 'jump'
    return 'potential-fallthrough'


def prior_contacts(path, claim, issues, call_targets):
    """All old catalog PCs and targets, including non-emitted target fields. Never decode an instruction."""
    starts=[a for a,b,e in claim]; hits=[]; targeted={}; next_seen=0
    def owner(va):
        j=bisect_right(starts,va)-1
        return claim[j][2] if j>=0 and va<claim[j][1] else None
    with path.open('rb') as f:
        need(f.readline().rstrip(b'\r\n')==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason','old site header')
        for line in f:
            cols=line.rstrip(b'\r\n').split(b'\t'); pc=int(cols[0],16); size=int(cols[1]); end=pc+size
            need(pc>=next_seen and 1<=size<=15,'old site order');next_seen=end
            if pc in call_targets:targeted[pc]=(cols[3].decode(),cols[4].decode(),cols[5].decode(),cols[7].decode())
            if cols[6]:
                t=int(cols[6],16); e=owner(t)
                if e is not None:
                    issues[e]['old-explicit-target'].append(pc);hits.append((hex(e),hex(pc),cols[3].decode(),'old-explicit-target',hex(t),cols[4].decode(),cols[5].decode(),cols[7].decode()))
            j=bisect_left(starts,end)-1
            if j>=0 and claim[j][1]>pc:
                e=claim[j][2];issues[e]['existing-site-overlap'].append(pc);hits.append((hex(e),hex(pc),cols[3].decode(),'existing-site-overlap','',cols[4].decode(),cols[5].decode(),cols[7].decode()))
            e=owner(end)
            if e is not None and e!=owner(pc) and cols[4] not in (b'JMP',b'RET'):
                issues[e]['old-fallthrough-or-resume'].append(pc);hits.append((hex(e),hex(pc),cols[3].decode(),'old-fallthrough-or-resume',hex(end),cols[4].decode(),cols[5].decode(),cols[7].decode()))
    return hits,targeted


def fip_shape(m, raw, op, dst, args, pc):
    if not (op=='COPY' and dst==FIP and args==[['const',pc,4]]):return False
    if m=='FLDZ':return raw==b'\xd9\xee'
    # Only real-memory /0 FLD, /2 FST or /3 FSTP; a numerical self literal in any other form is not exempt.
    return (m in ('FLD','FST','FSTP') and len(raw)>=2 and raw[0] in (0xd9,0xdd) and raw[1]<0xc0 and
            ((raw[1]>>3)&7)=={'FLD':0,'FST':2,'FSTP':3}[m])


def value_contacts(row, raw, owner, lookup):
    """Classify typed literal mentions of claimed bytes by exact occurrence, including held instructions."""
    pc,size,m,ops=row; out_rows=[]
    for ix,(op,dst,args) in enumerate(ops):
        for j,v in enumerate([dst,*args]):
            if v is None or v[0] not in ('ram','const'):continue
            e=lookup(v[1]);
            if e is None:continue
            role='unclassified'
            if j==1 and op in ('BRANCH','CBRANCH','CALL') and v[0]=='ram' and v[2]==4:role='typed-target'
            elif j==1 and fip_shape(m,raw,op,dst,args,pc):role='own-row-FIP'
            elif j==3 and op=='STORE' and dst is None and args==[RAM,ESP,['const',pc+size,4]] and m=='CALL' and ops[-1][0] in ('CALL','CALLIND'):role='held-indirect-resume' if ops[-1][0]=='CALLIND' else 'direct-resume-field'
            out_rows.append((owner,pc,ix,j,op,v[0],v[1],e,role))
    return out_rows


def projection(gap_path, packed_path, cuts, pe):
    """Splice the expected gap table and its concatenated raw payload as hash streams. No output authority."""
    h=hashlib.sha256(); payload=hashlib.sha256(); old_n=new_n=old_bytes=new_bytes=changes=0
    with gap_path.open('rb') as f,packed_path.open('rb') as p:
        header=f.readline();need(header==b'start\tend_exclusive\tbytes\tsha256\n','old gap header');h.update(header)
        for line in f:
            a,z,n,s=line.rstrip(b'\n').split(b'\t');a,z=int(a,16),int(z,16);n=int(n);block=p.read(n);old_n+=1;old_bytes+=n
            need(n==z-a and len(block)==n and digest(block).encode()==s,'old packed byte mismatch')
            if not cuts.get((a,z)):
                h.update(line);payload.update(block);new_n+=1;new_bytes+=n;continue
            changes+=1;need(pe.at(a,n,b'.text')==block,'packed gap vs PE')
            for lo,hi in residual((a,z),cuts[a,z]):
                b=memoryview(block)[lo-a:hi-a];h.update(f'{lo:#x}\t{hi:#x}\t{hi-lo}\t{digest(b)}\n'.encode('ascii'));payload.update(b);new_n+=1;new_bytes+=hi-lo
        need(not p.read(1),'old extra packed bytes')
    return {'old_gaps':old_n,'old_gap_bytes':old_bytes,'changed_old_gaps':changes,'remaining_gaps':new_n,'remaining_bytes':new_bytes,'gap_table_sha256':h.hexdigest(),'unlisted_bin_sha256':payload.hexdigest()}


def run(root, baseline, approved=None, expected=None, *, index_sha=None):
    b=root/'runs'/baseline; w=root/'runs'/W42; listing=b/'export/indexed'; seal=lambda n:pin(w/n,HASH[n]); outputs={}
    pe=PEMapping(pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',HASH['image']).read_bytes()); index=json.loads(seal('trial/index.json').read_bytes())
    ii,cc=LINEAGE[baseline];need(index_sha is None or ii==index_sha,'different published INDEX pin')
    catalog=json.loads(pin(b/'generated/generated.json',cc).read_bytes());inp=catalog['inputs'];file_sha=catalog['files']
    need(inp['client']==HASH['image'] and file_sha['sites.tsv']==SITES[baseline] and inp['functions']==OWNER[baseline] and inp['listing']==HASH['sho.text.jsonl.gz'] and file_sha['gaps.tsv']==HASH['gaps.tsv'],'predecessor catalog identity')
    baseline_idx=json.loads(pin(b/'INDEX.json',ii).read_bytes());need(baseline_idx['input_sha256']==HASH['image'] and baseline_idx['integrity']['generated/generated.json']==cc and baseline_idx['integrity']['generated/sites.tsv']==SITES[baseline],'predecessor INDEX identity')
    idx_name=f'runs/{baseline}/export/indexed/index.json';meta=json.loads(pin(listing/'index.json',inp['compiler'][idx_name]).read_bytes());need(meta['sha256']==HASH['image'] and meta['ram_id']==417 and all(meta['artifacts'][n]==v for n,v in HASH.items() if n.startswith('sho.text.')),'listing sidecar identity')
    need(index['authorized'] is False and index['rollback_verified'] is True and index['image']==HASH['image'] and index['gaps']==HASH['gaps.tsv'] and index['seeds']==HASH['seeds.tsv'] and index['packets']==HASH['trial/packets.jsonl'],'trial lineage')
    seeds={int(r['entry'],16):(int(r['gap'],16),int(r['end'],16),int(r['limit'],16)) for r in tsv(seal('seeds.tsv'))}; bodies={int(e,16):v for e,v in index['bodies'].items()}
    need(seeds.keys()==bodies.keys(),'body/seed keys'); gaps={(a,b) for a,b,_ in seeds.values()}; touched_gaps={}
    for r in tsv(pin(b/'generated/gaps.tsv',HASH['gaps.tsv'])):
        a=int(r['start'],16); z=int(r['end_exclusive'],16)
        if (a,z) in gaps:
            need(int(r['bytes'])==z-a and digest(pe.at(a,z-a,b'.text'))==r['sha256'],'gap geometry/image bytes'); touched_gaps[a,z]=r['sha256']
    need(touched_gaps.keys()==gaps,'missing predecessor gap')
    for e,(a,z,limit) in seeds.items():
        need(a<=e<limit<=z and limit==min((x for x in seeds if e<x<z),default=z),'foreign entry corridor')
    owners={}; intervals=[]
    for r in tsv(pin(b/'export/functions.tsv',OWNER[baseline])):
        owner=int(r['entry_va'],16); need(owner not in owners,'duplicate old owner')
        owners[owner]='thunk' if r['thunk']=='1' else 'handler' if re.search(r'(?:catch|unwind|handler|finally)@',r['name'],re.I) else 'ordinary'
        for span in r['inclusive_ranges'].split(';'):
            a,z=(int(j,16) for j in span.split('-')); intervals.append((a,z+1,owner))
    intervals.sort(); os=[a for a,z,o in intervals]; need(all(intervals[i-1][1]<=a for i,(a,z,o) in enumerate(intervals) if i),'invalid old owner intervals')
    left,right,oldlines,nbands=fence_rows(listing,gaps); regs={ (int(r['offset'],16),int(r['bytes'])):r['name'] for r in tsv(pin(listing/'sho.text.jsonl.gz.registers.tsv',HASH['sho.text.jsonl.gz.registers.tsv']))}; need(regs[4268,4]=='FPUInstructionPointer','FIP spelling')
    records=defaultdict(dict); packet_ranges=defaultdict(list); info=defaultdict(Counter); pissues=defaultdict(lambda:defaultdict(list)); fips=[]; proj=hashlib.sha256(); edge_rows=[]; components={}; hold=[]; census=[]; previous=0; totals=Counter(); projw=hashlib.sha256(); peer_ranges=[]; mentions=[]; call_targets=Counter()
    for e,body in bodies.items():
        for lo,hi in body['ranges']:peer_ranges.append((lo,hi,e))
    peer_ranges.sort(); active=[]
    for a,z,e in peer_ranges:
        active=[v for v in active if a<v[1]]
        for lo,hi,other in active: pissues[e]['overlap-other-trial'].append(a); pissues[other]['overlap-other-trial'].append(a)
        active.append((a,z,e))
    starts=[a for a,z,e in peer_ranges]
    def containing(v):
        i=bisect_right(starts,v)-1
        return peer_ranges[i][2] if i>=0 and v<peer_ranges[i][1] else None
    segmented=[]
    with seal('trial/packets.jsonl').open('rb') as f:
        for l in f:
            e,row,wh,rh=json.loads(l); pc,sz,m,ops=row; raw=bytes.fromhex(rh); widths=bytes.fromhex(wh)
            need(e in seeds and pc>=previous and len(raw)==sz and pe.at(pc,sz,b'.text')==raw,'PE/ordering/width'); previous=pc+sz
            need(asbytes([e,row,wh,rh])==l and raw.hex()==rh and widths.hex()==wh,'noncanonical transport'); typed_listing(row,widths,regs)
            normalized=asbytes(row); proj.update(normalized); projw.update(widths); kind,target=classify(row,raw,widths)
            if not segmented or (segmented[-1][0],segmented[-1][2])!=(e,pc):segmented.append([e,pc,pc,0,0,0,hashlib.sha256(),hashlib.sha256(),hashlib.sha256()])
            seg=segmented[-1];seg[2]=pc+sz;seg[3]+=1;seg[4]+=len(ops);seg[5]+=len(widths);seg[6].update(raw);seg[7].update(normalized);seg[8].update(widths)
            records[e][pc]=(sz,kind,target); packet_ranges[e].append((pc,pc+sz)); info[e].update({'rows':1,'bytes':sz,'ops':len(ops),'selectors':len(widths)})
            totals[kind]+=1
            if kind=='call':call_targets[target]+=1
            for origin,contact,ix,j,n,space,target_owner_va,hit,role in value_contacts(row,raw,e,containing):
                mentions.append((hex(origin),hex(contact),ix,j,n,space,hex(target_owner_va),hex(hit),role))
                if origin!=hit or role=='unclassified':pissues[hit]['foreign-or-unclassified-trial-mention'].append(contact)
            for ix,(n,out,args) in enumerate(ops):
                if FIP in args: pissues[e]['FIP-read'].append(pc)
                if out==FIP:
                    if fip_shape(m,raw,n,out,args,pc):
                        fips.append((hex(e),hex(pc),m,ix,rh,wh,'COPY(register:FPUInstructionPointer:4,const:own-row:4)'))
                    else:pissues[e]['non-self-FIP'].append(pc)
    need(sum(len(r) for r in records.values())==index['rows'],'packet count'); need(records.keys()==seeds.keys(),'missing seed packets')
    oldhits,target_sites=prior_contacts(pin(b/'generated/sites.tsv',SITES[baseline]),peer_ranges,pissues,call_targets)
    target_observations=[]
    for t,count in sorted(call_targets.items()):
        oi=bisect_right(os,t)-1; o=intervals[oi][2] if oi>=0 and t<intervals[oi][1] else None
        site=target_sites.get(t,('','','','')); role=owners.get(t) or ('nonentry-owned' if o is not None else 'ownerless' if site[1] else 'not-an-old-pc')
        target_observations.append((hex(t),count,role,hex(o) if o is not None else '',*site))
    for e in sorted(seeds):
        a,z,limit=seeds[e]; rows=records[e]; body=bodies[e]; spans=compact(packet_ranges[e]); claimed=tuple(map(tuple,body['ranges'])); g,marks,stats=graph(e,rows,owners); edge_rows.extend(marks)
        for k,v in pissues[e].items():g[k].extend(v)
        if not body['complete'] or not body['contained']:g['incomplete-or-foreign-trial'].append(e)
        if spans!=claimed:g['rows-do-not-tile-full-trial'].append(e)
        if not all(e<=x<y<=limit for x,y in claimed):g['outside-seed-corridor'].append(e)
        for lo,hi in claimed:
            i=bisect_left(os,hi)-1
            if i>=0 and intervals[i][1]>lo:g['existing-owner-overlap'].append(lo)
        if e not in rows:g['missing-entry-row'].append(e)
        if a==e and predecessor_type(left[a,z])=='potential-fallthrough':g['old-fallthrough'].append(left[a,z][0])
        if not g:components[e]=spans
        else:hold.append((hex(e),fmt(claimed),';'.join(k+':'+','.join(map(hex,sorted(set(v)))) for k,v in sorted(g.items()))))
        info_e=info[e]; census.append((hex(e),'hold' if g else 'ceiling',fmt(claimed),fmt(spans),hex(a),hex(z),hex(limit),hex(left[a,z][0]),predecessor_type(left[a,z]),hex(right[a,z][0]),info_e['rows'],info_e['bytes'],info_e['ops'],info_e['selectors'],*stats,';'.join(sorted(g))))
    outputs['components.tsv']=tab(('entry','start','end_exclusive','bytes','rows','ops','selector_bytes','mapped_bytes_sha256','normalized_row_stream_sha256','selector_stream_sha256','owner_status'),((hex(e),hex(lo),hex(hi),hi-lo,n,ops,k,a.hexdigest(),b.hexdigest(),c.hexdigest(),'ceiling' if e in components else 'hold') for e,lo,hi,n,ops,k,a,b,c in segmented))
    w39=root/'runs'/W39;loc={int(r['target'],16):r['status'] for r in tsv(pin(w39/'checks/locations38.tsv',LOCATIONS))};labels=[]
    for r in tsv(pin(w39/'labels.tsv',LABELS)):
        e=int(r['target'],16)
        if e in bodies:labels.append((hex(e),r['source'],r['line'],r['scope'],r['name'],r['role'],r['witness'],loc.get(e),'geometric-ceiling' if e in components else 'hold'))
    need({int(a[0],16) for a in labels}==seeds.keys() and all(a[-2]=='gap' for a in labels),'W39 method alignment')
    outputs['named_geometry.tsv']=tab(('entry','source','line','scope','name','role','witness','old_location','local_geometry_only'),sorted(labels,key=lambda r:(int(r[0],16),r[3],r[4],r[5])))
    outputs['prior_contacts.tsv']=tab(('entry','old_pc','old_owner','contact','destination','old_mnemonic','old_kind','old_reason'),oldhits)
    outputs['trial_mentions.tsv']=tab(('entry','pc','op_index','node_position','opcode','space','literal_value','target_body','role'),mentions)
    outputs['direct_destinations.tsv']=tab(('target','direct_trial_observations','role','prior_owner_at_target','prior_row_owner','prior_mnemonic','prior_kind','prior_reason'),target_observations)
    outputs['proposed.tsv']=tab(('entry','ranges'),[(hex(e),fmt(s)) for e,s in components.items()]); chosen=list(components) if approved is None else selected(approved,expected,components)
    span_by_gap=defaultdict(list)
    for e in chosen: span_by_gap[seeds[e][:2]].extend(components[e]);
    residues=[]
    for a,z in sorted(gaps):
        splits=residual((a,z),span_by_gap[a,z]); sub=compact(span_by_gap[a,z]); need(compact([*sub,*splits])==((a,z),),'gap reconstruction')
        for x,y in splits:residues.append((hex(a),hex(z),hex(x),hex(y),y-x,digest(pe.at(x,y-x,b'.text'))))
    outputs.update({'held.tsv':tab(('entry','claimed_ranges','hold_reasons_and_witnesses'),hold), 'census.tsv':tab(('entry','geometry','trial_ranges','packet_ranges','gap','gap_end_exclusive','seed_limit','previous_pc','previous_control','next_old_pc','row_count','byte_count','op_count','selector_bytes','structurally_seen','can_reach_own_ret','can_reach_ret_or_exact_tail','reasons'),census),'controls.tsv':tab(('entry','pc','classification','target','target_class','local_successors'),edge_rows),'fip.tsv':tab(('entry','pc','mnemonic','op_index','bytes','selectors','scope'),fips),'residual.tsv':tab(('old_gap','old_end_exclusive','residual_start','residual_end_exclusive','bytes','original_image_sha256'),residues)})
    summary={'baseline':baseline,'signature':'standalone static geometry-only; no policy grant','trial_entries':len(seeds),'complete_contained':sum(v['complete'] and v['contained'] for v in bodies.values()),'original_gaps':len(gaps),'old_owner_rows':len(owners),'old_owner_fragments':len(intervals),'signed_listing_bands_examined':nbands,'old_listing_rows_examined':oldlines,'trial_counts':dict(sum(info.values(),Counter())),'ordinary_and_held_control_shapes':dict(totals),'exact_fip_rows':len(fips),'geometry_ceiling':len(components),'held':len(hold),'selected':len(chosen),'selected_ranges':sum(len(components[e]) for e in chosen),'selected_counts':dict(sum((info[e] for e in chosen),Counter())),'nonempty_residual_fragments':len(residues),'combined_projected_listing_lines_sha256':proj.hexdigest(),'combined_projected_selectors_sha256':projw.hexdigest(),'artifact_sha256':{k:digest(v) for k,v in outputs.items()}}
    summary['predecessor_sha256']={'INDEX':ii,'generated.json':cc,'functions.tsv':OWNER[baseline],'sites.tsv':SITES[baseline],'gaps.tsv':HASH['gaps.tsv'],'unlisted.bin':file_sha['unlisted.bin'],'indexed/index.json':inp['compiler'][idx_name]}
    summary['selection_sha256']=digest(outputs['proposed.tsv']) if approved is None else expected
    summary['gap_projection']=projection(b/'generated/gaps.tsv',pin(b/'generated/unlisted.bin',file_sha['unlisted.bin']),span_by_gap,pe)
    need(summary['gap_projection']['old_gap_bytes']-summary['gap_projection']['remaining_bytes']==summary['selected_counts'].get('bytes',0),'wrong aggregate residual length')
    return outputs,summary


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__); cli.add_argument('--root',type=Path,default=ROOT);cli.add_argument('--baseline',choices=sorted(OWNER),default=W41);cli.add_argument('--baseline-index-sha');cli.add_argument('--approved',type=Path);cli.add_argument('--approved-sha');cli.add_argument('--out',type=Path,help='optional dedicated publication directory; otherwise stdout only');cli.add_argument('--receipt-only',action='store_true');args=cli.parse_args()
    need((args.approved is None)==(args.approved_sha is None),'approval and independent hash must be paired')
    need(not (args.approved is not None and args.out is not None and args.out.resolve()==OUT),'subset cannot overwrite the publication ceiling')
    art,result=run(args.root,args.baseline,args.approved.read_bytes() if args.approved else None,args.approved_sha,index_sha=args.baseline_index_sha)
    if args.out is not None:
        args.out.mkdir(parents=True,exist_ok=True)
        if not args.receipt_only:
            for k,v in art.items(): (args.out/k).write_bytes(v)
        (args.out/'receipt.json').write_bytes((json.dumps(result,indent=2,sort_keys=True)+'\n').encode('ascii'))
    print(json.dumps(result,sort_keys=True))
