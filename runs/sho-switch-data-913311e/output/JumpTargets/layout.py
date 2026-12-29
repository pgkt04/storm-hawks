"""Static W34 target certificate. No instruction interpretation; data is never a source of sites."""
import argparse
from array import array
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict, deque
import csv
from dataclasses import dataclass, field
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct

PIN_IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
PIN_ROWS = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
PIN_WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
PIN_OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
PIN_SITES = '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e'
PIN_CATALOG = '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'
PIN_CHECKPOINT = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
W2_PINS = {'intervals.tsv':'010bec3980d1cb3edcb82ef3956c5daa810c8db6409f4ef8110b2d789376bfd9',
           'coverage.json':'d38def1bd36bf50d4e854868c2f7dbc2e6141dbe12d4d72f8042761316839e17',
           'seeds.tsv':'8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17',
           'funclets.tsv':'9bc6a86729ef9dce977a1faf3b790a354549dd5a792420bce4bee6086b6bbfd6',
           'eh_stubs.tsv':'1cda4a539f3d6bb9eb8eca1ec2de4f3a55c95ed4005848865ee0d94e2beb31c8'}
COLS = ('pc','owner','cmp','ja','default','reg','table','targets')
LE32 = struct.Struct('<I')
SIB = {0x85:0,0x8d:4,0x95:8,0x9d:12,0xad:20,0xb5:24,0xbd:28}


def need(ok, msg):
    if not ok: raise ValueError(msg)


def digest(b): return hashlib.sha256(b).hexdigest()


def pinned(path, sha):
    blob = path.read_bytes()
    need(digest(blob) == sha, f'wrong SHA256: {path}')
    return blob


def tsv(blob): return csv.DictReader(io.StringIO(blob.decode('ascii')), delimiter='\t')


def u(x): return int(x, 16)


class Text:
    def __init__(self, blob):
        self.blob = blob
        pe = LE32.unpack_from(blob, 60)[0]
        need(blob[:2] == b'MZ' and blob[pe:pe+4] == b'PE\0\0', 'PE signature')
        machine, n, _, _, _, optlen, _ = struct.unpack_from('<HHIIIHH', blob, pe+4)
        opt = pe+24
        need(machine == 0x14c and struct.unpack_from('<H', blob, opt)[0] == 0x10b, 'PE32 x86')
        base = LE32.unpack_from(blob, opt+28)[0]
        sections = [opt+optlen+i*40 for i in range(n)]
        self.initialized = []
        for h in sections:
            vs,rva,rs,off=struct.unpack_from('<4I',blob,h+8); length=min(vs,rs)
            need(off+length<=len(blob),'outside initialized bytes')
            self.initialized.append((base+rva,off,length))
        starts = [h for h in sections if blob[h:h+8] == b'.text\0\0\0']
        need(len(starts) == 1, 'unique text')
        h, = starts
        virtual, rva, raw, self.off = struct.unpack_from('<4I', blob, h+8)
        flags = LE32.unpack_from(blob,h+36)[0]
        need(flags & 0x60000020 == 0x60000020 and not flags & 0x80000000 and 0 < virtual <= raw and self.off+raw <= len(blob), 'text backing/rights')
        self.lo, self.hi = base+rva, base+rva+virtual

    def get(self, a, b):
        need(self.lo <= a <= b <= self.hi, 'outside virtual text')
        return self.blob[self.off+a-self.lo:self.off+b-self.lo]

    def literal_refs(self, wanted):
        # Every byte offset in every initialized PE section, including misaligned
        # words. Presence is only an exclusion witness, never proof of an edge.
        for va,offset,length in self.initialized:
            for shift in range(min(length,4)):
                n=(length-shift)//4*4
                seq=memoryview(self.blob)[offset+shift:offset+shift+n]
                for i,(value,) in enumerate(struct.iter_unpack('<I',seq)):
                    if value in wanted: yield va+shift+4*i,value



def approved_rows(raw, locally_proven):
    """Compare complete canonical records, not sets of case addresses or PC-only keys."""
    header=('\t'.join(COLS)+'\n').encode('ascii')
    need(raw.startswith(header) and raw.endswith(b'\n') and b'\r' not in raw, 'noncanonical approval framing')
    stream=io.BytesIO(raw); stream.readline(); previous=-1; keep=[]
    for line in stream:
        pc=u(line.partition(b'\t')[0]); need(pc>previous and pc in locally_proven, 'duplicate, unsorted or unproven PC')
        need(line==('\t'.join(locally_proven[pc])+'\n').encode('ascii'),f'unproven fields at {pc:#x}')
        keep.append(pc); previous=pc
    need(bool(keep),'empty publication; use census mode instead')
    return keep


def post_layout(post, raw, pcs, catalog, sites):
    # Check the active dispatch table and every listed byte of occupancy against
    # W32, independently of a candidate catalog. This is not a linked-code seal.
    need((post/'switches.tsv').read_bytes()==raw,'sidecar differs from externally pinned approval')
    for rel in ('program.cpp','gaps.tsv','unlisted.bin','image_data.cpp','image_data.json','services.tsv','link_symbols.txt'):
        pinned(post/rel,catalog[rel])
    wanted={hex(p).encode():p for p in pcs}; seen=set()
    with (post/'sites.tsv').open('rb') as f:
        for old,new in zip(io.BytesIO(sites),f,strict=True):
            v=old.partition(b'\t')[0]
            if v in wanted:
                suffix=b'\tJMP\tstop\t\tindirect-or-local-branch\n'
                need(old.endswith(suffix) and new==old[:-len(suffix)]+b'\tJMP\tswitch\t\t\n','unexpected selected site change'); seen.add(v)
            else: need(old==new,'changed nonselected site')
    need(seen==set(wanted),'missing approved switch')

class Intervals:
    def __init__(self, rows):
        self.rows = sorted(rows)
        prev = 0
        for a,b,_ in self.rows:
            need(prev <= a < b,'overlapping or empty interval'); prev = b
        self.starts = [a for a,_,_ in self.rows]

    def containing(self, a, b):
        need(a<b, 'empty query')
        i = bisect_right(self.starts, a)-1
        return self.rows[i] if i>=0 and b<=self.rows[i][1] else None


@dataclass
class Shape:
    pc: int
    owner: int
    reg: int
    table: int
    cmp: int = 0
    ja: int = 0
    default: int = 0
    n: int = 0
    targets: tuple = ()
    gap: tuple = ()
    w2: str = ''
    holds: list = field(default_factory=list)
    target_ok: bool = False

    def hold(self, s):
        if s not in self.holds: self.holds.append(s)
    def fields(self):
        return [hex(getattr(self,k)) for k in COLS[:-1]]+[','.join(map(hex,self.targets))]


def expected_graph(s):
    # Three literal independent P-Code DAGs. No evaluation or algebraic folding.
    def v(k,i,w=4): return [k,i,w]
    def r(i,w=4): return v('register',i,w)
    def c(i): return v('const',i)
    def t(i,w=4): return v('unique',i,w)
    def op(name,out,*ins): return [name,out,list(ins)]
    old, diff, flag = t(400128), t(400640), t(98048,1)
    p, bits, low = t(301056), t(301312,1), t(301568,1)
    mul, off, dest = t(27904), t(28416), t(94720)
    return ([op('COPY',old,r(s.reg)), op('INT_LESS',r(512,1),old,c(s.n)),op('INT_SBORROW',r(523,1),old,c(s.n)),op('INT_SUB',diff,old,c(s.n)),op('INT_SLESS',r(519,1),diff,c(0)),op('INT_EQUAL',r(518,1),diff,c(0)),op('INT_AND',p,diff,c(255)),op('POPCOUNT',bits,p),op('INT_AND',low,bits,v('const',1,1)),op('INT_EQUAL',r(514,1),low,v('const',0,1))],
            [op('BOOL_OR',flag,r(512,1),r(518,1)),op('BOOL_NEGATE',t(98560,1),flag),op('CBRANCH',None,v('ram',s.default),t(98560,1))],
            [op('INT_MULT',mul,r(s.reg),c(4)),op('INT_ADD',off,c(s.table),mul),op('LOAD',dest,['space','ram',0],off),op('BRANCHIND',None,dest)])


def load_owners(blob):
    spans = []; funcs = {}
    for row in tsv(blob):
        entry = u(row['entry_va']); need(entry not in funcs, 'duplicate entry'); funcs[entry] = row
        ranges = [tuple(map(u,r.split('-'))) for r in row['inclusive_ranges'].split(';')]
        need(sum(b+1-a for a,b in ranges)==int(row['body_byte_count']), 'body count')
        spans.extend((a,b+1,entry) for a,b in ranges)
    return Intervals(spans), funcs


def scan_sites(text, sites, body, funcs):
    starts=array('I'); sizes=array('B'); owners=array('I'); spans=[]; prev=text.lo; totals=Counter(); shapes=[]
    hist=deque(maxlen=2)
    for row in io.BytesIO(sites):
        if row.startswith(b'va\t'): continue
        va,z,_,owner,form,kind,target,reason=row.rstrip(b'\n').split(b'\t'); a=u(va); z=int(z); owner=u(owner) if owner else 0
        need(prev<=a and 0<z<=15 and a+z<=text.hi,'overlap/outside text')
        if prev<a: spans.append((prev,a))
        prev=a+z
        i=body.containing(a,a+z); need((i[2] if i else 0)==owner, 'wrong site owner')
        if not i:
            j=bisect_left(body.starts,a); need(j==len(body.starts) or body.starts[j]>=a+z,'straddling owner start')
            j=bisect_right(body.starts,a)-1; need(j<0 or body.rows[j][1]<=a, 'straddling owner end')
        starts.append(a); sizes.append(z); owners.append(owner); totals[owner]+=z
        if form==b'JMP' and z==7:
            raw=text.get(a,a+7)
            if raw[:2]==b'\xff\x24' and raw[2] in SIB:
                s=Shape(a,owner,SIB[raw[2]],LE32.unpack_from(raw,3)[0]); shapes.append(s)
                if not owner or funcs[owner]['thunk']!='0': s.hold('unowned-or-thunk')
                if (kind,target,reason)!=(b'stop',b'',b'indirect-or-local-branch'): s.hold('baseline-jump-not-plain-stop')
                if len(hist)==2:
                    (ca,cz,co,cf,ck,ct),(ja,jz,jo,jf,jk,jt)=hist
                    if (cf,jf)!=(b'CMP',b'JA') or ca+cz!=ja or ja+jz!=a: s.hold('not-adjacent-cmp-ja')
                    else:
                        cb=text.get(ca,ja); jb=text.get(ja,a)
                        if len(cb)!=3 or cb[:2]!=bytes((0x83,0xf8+s.reg//4)) or not 0<cb[-1]<=127: s.hold('wrong-cmp-register-or-bound')
                        elif not ((jz==2 and jb[:1]==b'\x77') or (jz==6 and jb[:2]==b'\x0f\x87')): s.hold('wrong-ja-shape')
                        else:
                            s.cmp,s.ja,s.n=ca,ja,cb[-1]; s.default=a+int.from_bytes(jb[1 if jz==2 else 2:],'little',signed=True)
                            if (co,jo)!=(owner,owner) or (ck,jk)!=(b'native',b'branch') or ct or jt!=hex(s.default).encode(): s.hold('guard-ownership-or-lowering')
        hist.append((a,z,owner,form,kind,target))
    if prev<text.hi: spans.append((prev,text.hi))
    need(all(totals[e]==int(f['body_byte_count']) for e,f in funcs.items()),'incomplete body occupancy')
    return starts,sizes,owners,spans,shapes


def gap_proof(text, gap_blob, unlisted, actual):
    pos=0; result=[]
    for (a,b),r in zip(actual,tsv(gap_blob),strict=True):
        need((a,b,b-a)==(u(r['start']),u(r['end_exclusive']),int(r['bytes'])),'gap extent disagreement')
        raw=text.get(a,b); need(digest(raw)==r['sha256'] and raw==unlisted[pos:pos+b-a],'gap byte disagreement')
        result.append((a,b,pos)); pos+=b-a
    need(pos==len(unlisted),'unconsumed unlisted bytes')
    return Intervals(result)


def listing_graph(bundle, widths, starts, sizes, shapes):
    watched={a:(s,d) for s in shapes if s.cmp for a,d in zip((s.cmp,s.ja,s.pc),expected_graph(s))}
    cur=0; count=0
    with gzip.GzipFile(fileobj=io.BytesIO(bundle)) as f:
        for line,a,z in zip(f,starts,sizes,strict=True):
            x,y,rest=line.split(b',',2); need(int(x[1:])==a and int(y)==z,'W22/W32 occupancy disagreement')
            nw=line.count(b'["space",')
            if a in watched:
                s,d=watched[a]; _,_,mn,ops=json.loads(line)
                want='JMP' if a==s.pc else ('JA' if a==s.ja else 'CMP')
                if mn!=want or ops!=d: s.hold(f'literal-{want}-graph')
                if widths[cur:cur+nw]!=(b'\x04' if a==s.pc else b''): s.hold(f'literal-{want}-selector-width')
                count+=1
            cur+=nw
    need(cur==len(widths) and count==len(watched),'width framing or missing window')


def blocks_from_program(blob):
    prefix=b'static constinit const Block blocks[] = {\n'; _,sep,tail=blob.partition(prefix); need(sep,'missing blocks')
    chunk,end,_=tail.partition(b'};\n'); need(end,'unterminated blocks')
    blocks=[]
    for row in chunk.splitlines():
        m=re.fullmatch(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(\w+)\},',row); need(m,'bad block')
        a,b,owner=map(u,m.groups()[:3]); name=m[4].decode(); role='fn' if a==owner else ('part' if owner else 'orphan'); need(name==f'{role}_{a:08x}','wrong block symbol')
        blocks.append((a,b,owner))
    need(blob.endswith(b'static constinit const Program client{0x694faa,blocks,edges};\nconst Program& program() { return client; }\n}\n'), 'unselected blocks table')
    return Intervals(blocks)


def write_tsv(out, name, header, rows):
    with (out/name).open('w',encoding='ascii',newline='') as f:
        w=csv.writer(f,delimiter='\t',lineterminator='\n'); w.writerow(header); w.writerows(rows)


def run(root, out, gen, approved=None, post=None):
    runs=root/'runs'; src=runs/'sho-script-owners-913311e/export'; hist=runs/'sho-wave2-913311e/output/CoverageMap/data'
    catalog=json.loads(pinned(gen/'generated.json',PIN_CATALOG))['files']; need(catalog['sites.tsv']==PIN_SITES,'baseline pair')
    def g(k): return pinned(gen/k,catalog[k])
    def h(k): return pinned(hist/k,W2_PINS[k])
    text=Text(pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',PIN_IMAGE)); body,funcs=load_owners(pinned(src/'functions.tsv',PIN_OWNERS)); sites=g('sites.tsv')
    starts,sizes,owners,empty,shapes=scan_sites(text,sites,body,funcs)
    gaps=gap_proof(text,g('gaps.tsv'),g('unlisted.bin'),empty); blocks=blocks_from_program(g('program.cpp'))
    b=src/'indexed/sho.text.jsonl.gz'; listing_graph(pinned(b,PIN_ROWS),pinned(b.with_suffix('.gz.widths'),PIN_WIDTHS),starts,sizes,shapes)
    gf=list(tsv(g('functions.tsv'))); need(len(gf)==len(funcs) and all({k:r[k] for k in funcs[u(r['entry_va'])]}==funcs[u(r['entry_va'])] for r in gf),'W22/W32 function body disagreement')
    intervals=Intervals((u(r['lo']),u(r['hi_exclusive']),r['label']) for r in tsv(h('intervals.tsv')))
    need(json.loads(h('coverage.json'))['inputs']['sho.exe']==PIN_IMAGE,'W2 different image')
    denied=defaultdict(set)
    for r in tsv(h('seeds.tsv')):
        for p in ('va','redirect'):
            if r[p]: denied[u(r[p])].update(r['sources'].split(','))
    for r in tsv(h('funclets.tsv')): denied[u(r['va'])].add(r['kind']+'-funclet')
    w2_exact=0
    for r in tsv(h('eh_stubs.tsv')):
        denied[u(r['stub'])].add('eh-stub')
        for p in re.findall(r'0x[0-9a-f]+',r['parent_entries']): denied[u(p)].add('eh-installer-parent')
    for a,b,k in intervals.rows:
        if k in {'w0_catch','w0_unwind','eh_stub','cont_unwind','w0_thunk'}: denied[a].add(k)
    pages=json.loads(g('image_data.json'))
    need(pages['image_sha256']==PIN_IMAGE and all(text.hi<=u(sec['va']) or u(sec['va'])+sec['virtual_size']<=text.lo for sec in pages['sections']), 'tables text overlaps guest paging recipe')
    for r in tsv(pinned(root/'tools/offline/checkpoints.tsv',PIN_CHECKPOINT)):
        if r['image']=='sho':
            for p in [r['primary_va'], *r['additional_evidence_vas'].split()]:
                if p!='-': denied[u(p)].add('checkpoint:'+r['id'])
    denied[0x4012b0].add('window-procedure')
    banned=defaultdict(set)
    for p,why in denied.items():
        i=body.containing(p,p+1)
        if i: banned[i[2]].update(why)
    got=defaultdict(set); details=[]; intermediates={a:s for s in shapes if s.cmp for a in range(s.ja,s.pc+7)}
    guards={a for s in shapes if s.cmp for a in range(s.cmp,s.pc+7)}
    table_bytes=defaultdict(list); by_pc={s.pc:s for s in shapes}
    for s in shapes:
        if not s.cmp: continue
        end=s.table+4*(s.n+1)
        span=gaps.containing(s.table,end) if text.lo<=s.table<end<=text.hi else None
        if s.table%4 or not span: s.hold('incomplete-or-unaligned-unlisted-table'); continue
        s.gap=span[:2]
        if body.containing(s.table,s.table+1) or bisect_left(body.starts,end)!=bisect_left(body.starts,s.table): s.hold('table-overlaps-owner')
        s.targets=struct.unpack('<'+'I'*(s.n+1),text.get(s.table,end)); wh=intervals.containing(s.table,end); s.w2=wh[2] if wh else 'mixed'
        w2_exact+=bool(wh and wh[:2]==(s.table,end) and wh[2]=='jump_table')
        for p in range(s.table,end): table_bytes[p].append(s)
        for k,p in enumerate((s.default,*s.targets)):
            ix=bisect_left(starts,p); aligned=ix<len(starts) and starts[ix]==p; stop=p+(sizes[ix] if aligned else 1)
            fs=body.containing(p,stop); bs=blocks.containing(p,stop); w=intervals.containing(p,stop)
            details.append([hex(s.pc),'default' if not k else str(k-1),hex(p),hex(s.owner),str(bool(aligned)),hex(owners[ix]) if aligned else '',*(map(hex,fs[:2]) if fs else ('','')),*(map(hex,bs[:2]) if bs else ('','')),w[2] if w else 'mixed'])
            if not aligned: s.hold('target-not-listed:'+hex(p))
            elif not (s.owner and owners[ix]==s.owner and fs and fs[2]==s.owner and bs and bs[2]==s.owner): s.hold('target-owner-or-dispatch-mismatch:'+hex(p))
            if p in guards: s.hold('guard-target')
            if p in funcs: s.hold('entry-target')
            if aligned and (s.table<=p<end): s.hold('table-as-destination')
            if p in intermediates: intermediates[p].hold('switch-landing-bypasses-guard')
            got[p].add(s.pc)
        for p in (s.cmp,s.ja,s.pc):
            ix=bisect_left(starts,p); bs=blocks.containing(p,p+sizes[ix]); need(bs and bs[2]==s.owner, 'guard block disagrees')
        if s.ja in funcs or s.pc in funcs: s.hold('alternate-entry')
        s.target_ok=not s.holds
        if s.owner in banned: s.hold('protected-owner:'+','.join(sorted(banned[s.owner])))
        for p in (s.default,*s.targets):
            if p in denied: s.hold('protected-target:'+','.join(sorted(denied[p])))
    incoming=[]; alias_rows=[]
    external_cases=[]
    for src_addr,p in text.literal_refs(intermediates.keys()|table_bytes.keys()|got.keys()):
        if p in intermediates:
            s=intermediates[p]; s.hold('absolute-word-into-guard'); incoming.append([hex(s.pc),hex(src_addr),hex(p),'possible-absolute-reference'])
        for s in table_bytes.get(p,()):
            allowed=src_addr==s.pc+3 and p==s.table
            if not allowed: s.hold('unexplained-table-address-word')
            alias_rows.append([hex(s.pc),hex(src_addr),hex(p),'jmp-disp32' if allowed else 'unexplained-table-byte'])
        for sp in got.get(p,()):
            s=by_pc[sp]; within=s.table<=src_addr<s.table+4*len(s.targets) and (src_addr-s.table)%4==0
            if not within: alias_rows.append([hex(sp),hex(src_addr),hex(p),'extra-destination-word'])
    for line in io.BytesIO(sites):
        if line.startswith(b'va\t'): continue
        v,z,_,o,m,k,t,_=line.rstrip(b'\n').split(b'\t'); a=u(v); e=a+int(z)
        # Include even stopped direct transfers as conservative references; call continuations are not JMP continuations.
        if t and (p:=u(t)) in intermediates:
            s=intermediates[p]; s.hold('alternate-direct-reference'); incoming.append([hex(s.pc),hex(a),hex(p),k.decode()+'-explicit'])
        if t and (dest:=u(t)) in got:
            for sp in got[dest]:
                s=by_pc[sp]
                src_owner=u(o) if o else 0
                if src_owner!=s.owner:
                    external_cases.append([hex(s.pc),hex(a),hex(src_owner),hex(dest),k.decode()])
                    s.hold('foreign-direct-reference-to-case')
        if t and u(t) in table_bytes:
            for s in table_bytes[u(t)]:
                s.hold('explicit-reference-into-table'); incoming.append([hex(s.pc),hex(a),hex(u(t)),k.decode()+'-explicit-table'])
        if e in intermediates:
            s=intermediates[e]; expected=s.cmp if e==s.ja else s.ja
            if expected!=a: s.hold('alternate-fall-or-resume'); incoming.append([hex(s.pc),hex(a),hex(e),'sequential'])
    # The case layout is static evidence, not code to run. A band switch cannot dispatch an interior PC.
    verified_cases=set()
    for p in sorted(got.keys()|set(intermediates)|{s.cmp for s in shapes if s.cmp}):
        ix=bisect_left(starts,p)
        if ix<len(starts) and starts[ix]==p: verified_cases.add(p)
    by_band=defaultdict(set)
    for a in verified_cases: by_band[a&~0xffff].add(a)
    for band,pcs in by_band.items():
        raw=g(f'bands/{band:08x}.cpp'); hits=Counter()
        fn=re.compile(rb'^Transfer (fn|part|orphan)_([0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\nswitch\(pc\) \{\n',re.M)
        for m in fn.finditer(raw):
            first=u(m[2]); bl=blocks.containing(first,first+1); need(bl and bl[0]==first,'unexpected generated block')
            a,b,o=bl; expected='fn' if a==o else ('part' if o else 'orphan'); need(m[1].decode()==expected,'block tag')
            if not any(a<=p<b for p in pcs): continue
            end=raw.index(b'default: return stop(pc,"dispatch","unaligned instruction");\n}\n}',m.end())
            for ma in re.finditer(rb'^case (0x[0-9a-f]+):\n// guest (0x[0-9a-f]+) size=(\d+) ops=\d+ kind=\w+\n',raw[m.end():end],re.M):
                p=u(ma[1]); need(a<=p<b,'case in wrong function')
                if p in pcs:
                    need(ma[1]==ma[2] and sizes[bisect_left(starts,p)]==int(ma[3]), 'case metadata'); hits[p]+=1
        need(hits=={p:1 for p in pcs}, 'missing/duplicate generated destination case')
    if approved is not None:
        allowed={s.pc:s.fields() for s in shapes if not s.holds}
        pcs=approved_rows(approved,allowed)
        if post: post_layout(post,approved,pcs,catalog,sites)
        print(f'Externally supplied {len(pcs)} rows pass local target certificate; no independent grant.')
    if out is None: return
    out.mkdir(exist_ok=True,parents=True)
    write_tsv(out,'structural.tsv',COLS,(s.fields() for s in shapes if s.target_ok))
    write_tsv(out,'proposed.tsv',COLS,(s.fields() for s in shapes if not s.holds))
    write_tsv(out,'aliases.tsv',('pc','word_va','value','classification'),alias_rows)
    write_tsv(out,'external-case-refs.tsv',('pc','source','source_owner','destination','kind'),external_cases)
    write_tsv(out,'table-bytes.tsv',('pc','table','end','byte_count','raw_sha256','w2_interval_lo','w2_interval_end','w2_label'),
              ([hex(s.pc),hex(s.table),hex(b),str(b-s.table),digest(text.get(s.table,b)),hex(iv[0]),hex(iv[1]),iv[2]]
               for s in shapes if s.targets for b in (s.table+4*len(s.targets),) for iv in (intervals.containing(s.table,b) or (0,0,'mixed'),)))
    write_tsv(out,'holds.tsv',('pc','owner','table','reasons'),([hex(s.pc),hex(s.owner),hex(s.table),';'.join(s.holds)] for s in shapes if s.holds))
    write_tsv(out,'windows.tsv',(*COLS,'limit','gap_lo','gap_end','w2_table_label','status'),(s.fields()+[str(s.n),*(map(hex,s.gap) if s.gap else ('','')),s.w2,';'.join(s.holds) or 'target-pass'] for s in shapes if s.cmp))
    write_tsv(out,'destinations.tsv',('pc','slot','va','owner','listed','site_owner','body_lo','body_end','block_lo','block_end','w2_label'),details)
    write_tsv(out,'other_ingress.tsv',('pc','source','destination','reference'),incoming)
    print(json.dumps({'sites':len(starts),'owners':len(funcs),'gaps':len(empty),'blocks':len(blocks.rows),'indexed':len(shapes),'raw_shape':sum(bool(s.cmp) for s in shapes),'target_pass':sum(not s.holds for s in shapes),'case_and_default_witnesses':len(details),'distinct_case_and_guard_pcs_checked':len(verified_cases),'w2_exact_table_extent':w2_exact,'w2_tables':dict(Counter(s.w2 for s in shapes if s.cmp)),'hold_reasons':dict(Counter(h for s in shapes for h in s.holds)),'proposed_sha256':digest((out/'proposed.tsv').read_bytes())},indent=2))


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root',required=True,type=Path); ap.add_argument('--out',type=Path)
    ap.add_argument('--baseline',required=True,type=Path); ap.add_argument('--baseline-sha',required=True); ap.add_argument('--baseline-catalog-sha',required=True)
    ap.add_argument('--approved',type=Path); ap.add_argument('--approved-sha'); ap.add_argument('--post',type=Path)
    a=ap.parse_args(); need((a.baseline_sha,a.baseline_catalog_sha)==(PIN_SITES,PIN_CATALOG),'external W32 pins')
    need(bool(a.approved)==bool(a.approved_sha) and (a.approved or a.out) and (not a.post or a.approved),'required approval/pin or census output')
    run(a.root,a.out,a.baseline,pinned(a.approved,a.approved_sha) if a.approved else None,a.post)
