"""Identify prospective owner intervals, never transfers, on the sealed W14 baseline.
Only stdlib text, directory records and original instruction-byte predicates. No VM.
"""
import argparse
import bisect
import collections
import csv
import gzip
import hashlib
import io
import itertools
import json
import re
import struct
from dataclasses import dataclass
from pathlib import Path

BASE = 0x400000
ATEXIT = 0x694c8c
TABLE, TABLE_END = 0x8a4a48, 0x8a68d0
INDEX = 'cf5d8920c4878ba195ffcd3d54705e107ca42376d0e32ae894039825e0124f93'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
OWNERS = 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b'
REG = '7fbd825aa980f7b4f53d5a196978f73b2e29d123b052143bd92cffa2cd517aa2'
IR = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
SITES = '9b5ee5e59ed724f9816b6081886bcd0e381ea26a25c4acadfde36c78a68ca41a'
REASONS = ('registered_plain_return', 'registered_direct_tail')
PROPOSAL = 'entry\troot\tpush\tregistration_call\tend_exclusive\treason'
REGFIELDS = 'index slot root push argument intervening_stores registration_call encoded_resume resume_op immediate_cleanup_bytes argument_last_va argument_last_class other_owner'.split()


class Refusal(ValueError):
    """A structurally unsupported candidate, with an evidence position where available."""


def require(ok, why):
    if not ok:
        raise Refusal(why)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def u32(data, off=0):
    return struct.unpack_from('<I', data, off)[0]


def pin(path, want, pins):
    data = path.read_bytes()
    if digest(data) != want:
        raise ValueError(f'input pin: {path}')
    pins[path.as_posix()] = want
    return data


class PE:
    def __init__(self, raw):
        self.raw = raw
        nt = u32(raw, 60)
        require(raw[:2] == b'MZ' and raw[nt:nt+6] == b'PE\0\0L\x01', 'PE32 machine')
        n, opt = struct.unpack_from('<H12xH', raw, nt+6)
        hdr = nt+24
        require(raw[hdr:hdr+2] == b'\x0b\x01' and u32(raw, hdr+28) == BASE and u32(raw, hdr+92) >= 13, 'PE32 headers')
        self.dir = [struct.unpack_from('<II', raw, hdr+96+i*8) for i in range(13)]
        self.sec = {}
        for name, virtual, rva, size, off, flags in struct.iter_unpack('<8s4I12xI', raw[hdr+opt:hdr+opt+40*n]):
            name = name.rstrip(b'\0').decode('ascii')
            require(name not in self.sec and off+size <= len(raw), 'PE section bounds')
            self.sec[name] = (BASE+rva, virtual, min(size, virtual), off, flags)
        for name, flags in (('.text',0x60000020),('.data',0xc0000040),('.rdata',0x40000040)):
            require(self.sec[name][4] == flags, 'PE section permissions')
        self.text, self.text_size, _, self.text_off, _ = self.sec['.text']
        require(self.in_section('.text', self.text, self.text_size, True), 'partially file-backed text')
        require(self.dir[3] == (0,0), 'unrecognized exception directory')

    def in_section(self, name, a, size, backed=False):
        start, v, physical, _, _ = self.sec[name]
        return size > 0 and start <= a and a+size <= start+(physical if backed else v)

    def offset(self, a, size):
        for name, (start, _, _, off, _) in self.sec.items():
            if self.in_section(name, a, size, True):
                return off+a-start
        raise ValueError(f'unmapped bytes: {a:#x}+{size}')

    def read(self, a, size):
        off = self.offset(a, size)
        return self.raw[off:off+size]

    def words(self, a, count):
        return struct.unpack('<'+'I'*count, self.read(a, count*4))

    def text_at(self, a, n):
        require(self.in_section('.text', a, n, True), 'outside initialized .text')
        k = self.text_off+a-self.text
        return self.raw[k:k+n]


def handler_points(pe, program):
    """Inert EH3 FuncInfo, SEH4 scope rows, installer literals and SafeSEH RVAs."""
    by = collections.defaultdict(set)
    def add(a, family):
        if pe.in_section('.text', a, 1, True):
            by[family].add(a)
    rd, _, size, off, _ = pe.sec['.rdata']
    words = struct.iter_unpack('<I', memoryview(pe.raw)[off:off+size-size%4])
    for i,(v,) in enumerate(words):
        if 0x19930520 <= v <= 0x19930522:
            _, states, unwind, tries, blocks = pe.words(rd+4*i, 5)
            require(states < 5000 and tries < 500, 'unsupported FuncInfo')
            for j in range(states):
                add(pe.words(unwind+8*j,2)[1], 'unwind')
            for j in range(tries):
                *_, catches, at = pe.words(blocks+20*j,5)
                require(catches < 500, 'unsupported catch map')
                for k in range(catches):
                    add(pe.words(at+16*k,4)[3], 'catch')
    for m in re.finditer(rb'\x68(.{4})\x64\xa1\0\0\0\0', pe.text_at(pe.text,pe.text_size), re.S):
        add(u32(m[1]), 'fs_installer')
    opens = []
    for line in program.splitlines():
        if b'FrameAction::open' in line:
            m = re.fullmatch(rb'\{(0x[0-9a-f]+),0x[0-9a-f]+,0x[0-9a-f]+,FrameAction::open,[0-9]+,0x[0-9a-f]+,0x[0-9a-f]+\},',line)
            require(m, 'unknown frame-open metadata')
            opens.append(int(m[1],16))
    require(opens and len(opens) == len(set(opens)), 'frame opens')
    for va in opens:
        p = pe.text_at(va-5,5)
        require(p[0] == 0x68, 'scope anchor')
        at = u32(p,1)+16
        for j in range(5000):
            level, filt, body = pe.words(at+12*j,3)
            if (level != 0xfffffffe and level >= j) or not pe.in_section('.text', body, 1) or (filt and not pe.in_section('.text', filt, 1)):
                break
            add(body,'scope'); add(filt,'scope')
        else:
            raise ValueError('unbounded scope')
        require(j, 'empty scope')
    load_rva, directory_size = pe.dir[10]
    config = BASE+load_rva
    # This PE directory advertises 64 bytes. Its own file-backed Size includes
    # the standard 72-byte PE32 SEHandlerTable/SEHandlerCount tail.
    require(directory_size >= 64 and pe.in_section('.rdata',config,72,True) and pe.words(config,1)[0] >= 72, 'SafeSEH header')
    table,count = pe.words(config+64,2)
    require(count and pe.in_section('.rdata',table,count*4,True), 'SafeSEH bounds')
    for rva in pe.words(table,count):
        require(pe.in_section('.text', BASE+rva, 1, True), 'SafeSEH nontext')
        add(BASE+rva,'safe_seh')
    return by


class Owners:
    def __init__(self, approved, generated):
        self.fn = {}; intervals = []
        def rows(blob):
            return (line.rstrip(b'\r\n').decode('ascii').split('\t') for line in io.BytesIO(blob))
        for i,(old,new) in enumerate(itertools.zip_longest(rows(approved),rows(generated))):
            require(old and new and old == new[:6] and len(new)==9, 'W14/W13 function row mismatch')
            if i == 0:
                require(old == 'entry_va name thunk name_source body_byte_count inclusive_ranges'.split() and new[6:]==['instructions','ops','stops'], 'function header')
                continue
            va, name, thunk, _, size, ranges = old; a = int(va,16)
            spans = [(int(u,16),int(v,16)+1) for u,v in (s.split('-') for s in ranges.split(';'))]
            require(a not in self.fn and all(s<b for s,b in spans) and sum(b-s for s,b in spans)==int(size) and any(s<=a<b for s,b in spans), 'bad owner interval')
            self.fn[a] = (name,thunk,spans)
            intervals.extend((s,b,a) for s,b in spans)
        self.spans = sorted(intervals); self.starts = [s for s,_,_ in self.spans]
        require(all(b<=t for (_,b,_),(t,_,_) in zip(self.spans,self.spans[1:])), 'overlapping owner spans')

    def intersects(self, a, end):
        i=bisect.bisect_left(self.starts,end)-1
        if i>=0 and self.spans[i][1]>a:
            return self.spans[i]
        return None


@dataclass(frozen=True)
class Row:
    a: int
    b: bytes
    form: str
    ir: list
    owner: int
    kind: str
    target: int
    why: str
    @property
    def end(self): return self.a+len(self.b)


def imm(n): return ['const',n,4]
def reg(n,w=4): return ['register',n,w]
def ram(n,w=4): return ['ram',n,w]
ESP,EIP,MEM = reg(16),reg(644),['space','ram',0]
DOWN = ['INT_SUB',ESP,[ESP,imm(4)]]
UP = ['INT_ADD',ESP,[ESP,imm(4)]]
def store(value): return ['STORE',None,[MEM,ESP,value]]
RET = [['LOAD',EIP,[MEM,ESP]],UP,['RETURN',None,[EIP]]]


def push(r, arg):
    require(r.form=='PUSH' and r.b == b'\x68'+struct.pack('<I',arg) and len(r.ir)==3, 'push_encoding')
    tmp=['unique',544512,4]
    require(r.ir==[['COPY',tmp,[imm(arg)]],DOWN,store(tmp)], 'push_ir')


def rel(r):
    return r.end+int.from_bytes(r.b[1:],'little',signed=True)


def registration_call(r, target):
    require(r.form=='CALL' and len(r.b)==5 and r.b[0]==0xe8 and rel(r)==target, 'registration_e8')
    require(r.ir==[DOWN,store(imm(r.end)),['CALL',None,[ram(target)]]], 'registration_call_ir')
    require((r.kind,r.target,r.why)==('call',target,''), 'registration_call_ledger')


def native(r):
    return (r.kind,r.target,r.why)==('native',0,'')


def absolute_store(r, pe):
    """Finite non-stack absolute store grammar. Compare every byte field to the COPY operands."""
    b = r.b
    require(r.form=='MOV' and native(r), 'non_native_store')
    if len(b)==10 and b[:2]==b'\xc7\x05':
        addr,w,src=u32(b,2),4,imm(u32(b,6))
    elif len(b)==5 and b[0] in (0xa2,0xa3):
        w=1 if b[0]==0xa2 else 4
        addr,src=u32(b,1),reg(0,w)
    elif len(b)==6 and b[0]==0x89 and b[1]&0xc7==0x05:
        addr,w,src=u32(b,2),4,reg(((b[1]>>3)&7)*4)
    else:
        raise Refusal('unsupported_absolute_store')
    require(pe.in_section('.data',addr,w), 'store_outside_data')
    require(r.ir==[['COPY',ram(addr,w),[src]]], 'store_ir')


def literal_move(r,pe):
    require(r.form=='MOV' and native(r), 'non_native_body')
    if len(r.b)==5 and 0xb8<=r.b[0]<=0xbf:
        dst=(r.b[0]-0xb8)*4; val=u32(r.b,1)
        require(dst!=16 and pe.in_section('.data',val,1) and r.ir==[['COPY',reg(dst),[imm(val)]]], 'body_receiver_ir')
    else:
        absolute_store(r,pe)


def terminal(r, pe, *, preceding=False):
    if r.form=='RET':
        require(r.b==b'\xc3' and r.ir==RET and (r.kind,r.target,r.why)==('ret',0,''), 'return_ir')
        return 0
    require(r.form=='JMP', 'no_closed_terminal')
    if (r.b[:1],len(r.b)) in ((b'\xe9',5),(b'\xeb',2)):
        dst=rel(r)
        require(pe.in_section('.text',dst,1,True) and r.target==dst and r.ir==[['BRANCH',None,[ram(dst)]]], 'tail_ir')
        require((r.kind,r.why) in (('stop','out-of-body-branch'),('branch','')) if preceding else (r.kind,r.why)==('stop','out-of-body-branch'), 'tail_ledger')
        return dst
    if preceding and len(r.b)==6 and r.b[:2]==b'\xff\x25':
        ptr=u32(r.b,2); rva,n=pe.dir[12]; start=BASE+rva
        require(start<=ptr and ptr+4<=start+n and (ptr-start)%4==0 and r.ir==[['BRANCHIND',None,[ram(ptr)]]] and r.kind=='stop' and not r.target and r.why=='indirect-or-local-branch', 'predecessor_iat_jump')
        return 0
    raise Refusal('indirect_or_unsupported_tail')


def in_interval(points,a,b):
    i=bisect.bisect_left(points,a)
    return points[i] if i<len(points) and points[i]<b else None


def boundary(pe,start,end):
    require(0<=end-start<=15 and (start==end or pe.text_at(start,end-start)==b'\xcc'*(end-start)), 'ambiguous_padding')


def ordinary_entry(owners,entry_sites,target):
    # Exclude thunks, named handlers, interior labels and unlisted entry points.
    r=owners.fn.get(target)
    require(r and r[0]==f'FUN_{target:08x}' and r[1]=='0' and entry_sites.get(target)==('native',0,''), 'tail_not_ordinary_entry')


def checked_closure(target,edges,hazards):
    seen={target}; todo=[target]
    while todo:
        a=todo.pop()
        if a in hazards:
            raise Refusal('tail_policy_closure:'+hex(a)+':'+','.join(sorted(hazards[a])))
        for b in sorted(edges.get(a,()),reverse=True):
            if b not in seen:
                seen.add(b); todo.append(b)
    return sorted(seen)


def absolute_refs(raw, bands):
    out=collections.defaultdict(list)
    for high in bands:
        pat=struct.pack('<H',high); j=raw.find(pat,2)
        while j!=-1:
            out[u32(raw,j-2)].append(j-2)
            j=raw.find(pat,j+1)
    return out


def no_alias(refs, points, a, end, push_offset):
    i=bisect.bisect_left(points,a); j=bisect.bisect_left(points,end)
    require(points[i:j]==[a] and refs[a]==[push_offset+1], 'competing_absolute_reference')


def branch_encoding(va,b):
    op=b[0]
    if op in (0xe8,0xe9) and len(b)==5 or (op==0xeb or 0x70<=op<=0x7f or 0xe0<=op<=0xe3) and len(b)==2:
        return va+len(b)+int.from_bytes(b[1:],'little',signed=True)
    if op==0x0f and len(b)==6 and 0x80<=b[1]<=0x8f:
        return va+len(b)+int.from_bytes(b[2:],'little',signed=True)
    require(op==0xff and len(b)>=2 and ((b[1]>>3)&7) in (2,3,4,5), 'unknown_transfer_encoding')
    return 0


class Scan:
    def __init__(self,pe,owners,registrations,listing,sites,denied,handlers):
        self.rows={};self.prev={};self.entries={};self.refs=collections.defaultdict(set)
        self.operands=collections.defaultdict(set)
        self.edges=collections.defaultdict(set);self.hazards=collections.defaultdict(set)
        self.denied=denied;self.gated_targets=set();self.count=0
        args={int(x['argument'],0) for x in registrations if not owners.intersects(int(x['argument'],0),int(x['argument'],0)+1)}
        roots={int(x['root'],0) for x in registrations if int(x['argument'],0) in args}
        bands={a>>16 for a in args}
        watch=bands|{int(x['push'],0)>>16 for x in registrations if int(x['root'],0) in roots}
        # Coarse decimal prefixes accelerate matching the pinned compact JSON
        # grammar. The integer band check below is still exact. No IR is executed.
        prefixes=sorted({str(v).encode() for h in bands for v in range((h<<16)//100000,(((h+1)<<16)-1)//100000+1)})
        operand=re.compile(rb'\["(?:const|ram)",((?:'+b'|'.join(prefixes)+rb')[0-9]{5}),[0-9]+\]')
        site_file=io.BytesIO(sites)
        require(site_file.readline().strip()==b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'site header')
        prev_end=pe.text;prev_record=None
        with gzip.GzipFile(fileobj=io.BytesIO(listing)) as stream:
            for line,irline in itertools.zip_longest(site_file,stream):
                require(line is not None and irline is not None, 'IR/ledger length mismatch')
                a,n,nops,home,form,kind,target,why=line.rstrip(b'\r\n').split(b'\t'); a=int(a,16); n=int(n)
                home=int(home,16) if home else 0; target=int(target,16) if target else 0
                k=kind.decode(); m=form.decode(); reason=why.decode('ascii')
                ia,sz,mn,rest=irline.split(b',',3)
                require(a>=prev_end and n>0 and int(ia[1:])==a and n==int(sz) and mn==b'"'+form+b'"', 'IR/site coverage mismatch')
                interval=owners.intersects(a,a+n)
                require((not interval and not home) or (interval and interval[0]<=a and a+n<=interval[1] and interval[2]==home), 'site/range ownership mismatch')
                def transfer(dest):
                    if dest and dest>>16 in watch:
                        self.refs[dest].add(a)
                if target: transfer(target)
                for dest in DIRECT.findall(rest): transfer(int(dest))
                for encoded in operand.findall(rest):
                    value=int(encoded)
                    if value>>16 in bands:self.operands[value].add(a)
                if m.startswith(('J','LOOP','CALL')):
                    transfer(branch_encoding(a,pe.text_at(a,n)))
                if home==a: self.entries[a]=(k,target,reason)
                if a in denied:
                    if home: self.hazards[home].add('checkpoint')
                    if target:self.gated_targets.add(target)
                if k in {'service','bind','invoke','initializer','data'} and home: self.hazards[home].add(k)
                if k in {'branch','call'} and home and target:
                    dest=owners.intersects(target,target+1)
                    if dest and dest[2]!=home:
                        if dest[2]!=target or target in handlers:self.hazards[home].add('interior_or_handler_edge')
                        self.edges[home].add(dest[2])
                    elif not dest: self.hazards[home].add('unknown_edge')
                record=(a,n,int(nops),m,home,k,target,reason,rest)
                if a in args:
                    require(prev_record is not None, 'missing predecessor')
                    self.prev[a]=self.make(pe,prev_record)
                if a>>16 in bands or home in roots or a in (ATEXIT,0x694da1):
                    self.rows[a]=self.make(pe,record)
                prev_record=record;prev_end=a+n;self.count+=1
        for a in self.gated_targets:self.hazards[a].add('gated_callee')
        for a in handlers:self.hazards[a].add('handler')
        self.ref_targets=sorted(self.refs)
        self.operand_points=sorted(self.operands)
        self.positions=sorted(self.rows)
        self.absolute=absolute_refs(pe.raw,watch)
        self.abs_points=sorted(self.absolute)

    @staticmethod
    def make(pe,record):
        a,n,nops,m,home,k,target,why,rest=record
        ir=json.loads(rest.rstrip()[0:-1]); require(len(ir)==nops, 'W14 operation count mismatch')
        return Row(a,pe.text_at(a,n),m,ir,home,k,target,why)

# All direct RAM destinations irrespective of mnemonic or generated kind. Local P-code
# branch displacements use const-space, not a guest VA. No operation is evaluated.
DIRECT=re.compile(rb'\["(?:C?BRANCH|CALL)",null,\[\["ram",([0-9]+),[0-9]+\]')


def register(q,pe,own,scan):
    a,root,push_va,call,resume,slot=[int(q[k],0) for k in ('argument','root','push','registration_call','encoded_resume','slot')]
    require(TABLE<=slot<TABLE_END and slot==TABLE+int(q['index'])*4 and pe.in_section('.rdata',slot,4,True) and pe.words(slot,1)==(root,), 'initializer_slot')
    name,thunk,ranges=own.fn[root];require(thunk=='0' and len(ranges)==1 and ranges[0][0]==root and root<=push_va<call<resume<ranges[0][1], 'ambiguous_registering_owner')
    def at(v):
        row=scan.rows.get(v);require(row and row.owner==root,'registration_owner');return row
    first=at(push_va); require(native(first),'registration_push_gate');push(first,a)
    cur=first.end;gap=0
    while cur<call:
        r=at(cur);absolute_store(r,pe);cur=r.end;gap+=1
    require(cur==call and gap==int(q['intervening_stores']), 'registration_window')
    r=at(call); registration_call(r,ATEXIT)
    require(resume==r.end and at(resume).form==q['resume_op'],'registration_resume')
    require(in_interval(scan.ref_targets,push_va+1,r.end) is None,'registration_bypass_reference')
    require(in_interval(scan.abs_points,push_va+1,r.end) is None,'registration_bypass_literal')
    require(in_interval(sorted(scan.denied),push_va,r.end) is None,'registration_checkpoint')
    return gap


def candidate(q,pe,own,sc,handlers,handler_points_sorted):
    a,root,ps,cl=[int(q[k],0) for k in ('argument','root','push','registration_call')]
    require(not own.intersects(a,a+1), 'already_owned')
    require(q['argument_last_class']=='orphan-entry' and not q['argument_last_va'] and not q['other_owner'], 'registration_class')
    gap=register(q,pe,own,sc)
    require(root not in handlers and in_interval(handler_points_sorted,ps,cl+5) is None,'registration_handler')
    require(a%16==0 and a in sc.rows and a in sc.prev,'uncorroborated_start')
    prev=sc.prev[a];terminal(prev,pe,preceding=True);boundary(pe,prev.end,a)
    pos=a;count=0;body=[]
    while True:
        r=sc.rows.get(pos);require(r is not None,'unlisted_body_byte')
        require(not r.owner and not own.intersects(pos,r.end),'owned_body_byte')
        body.append(r);pos=r.end
        if r.form in ('JMP','RET'):
            dest=terminal(r,pe);break
        if r.form!='MOV': raise Refusal('body_call_branch_or_unsupported_form:'+r.form)
        literal_move(r,pe);count+=1
    require(count,'empty_body')
    require(in_interval(handler_points_sorted,a,pos) is None,'handler_overlap')
    require(in_interval(sorted(sc.denied|sc.gated_targets),a,pos) is None,'checkpoint_overlap')
    require(in_interval(sc.ref_targets,a,pos) is None,'listed_incoming_transfer')
    no_alias(sc.absolute,sc.abs_points,a,pos,pe.offset(ps,5))
    lo=bisect.bisect_left(sc.operand_points,a);hi=bisect.bisect_left(sc.operand_points,pos)
    require(sc.operand_points[lo:hi]==[a] and sc.operands[a]=={ps}, 'competing_ir_reference')
    i=bisect.bisect_left(sc.positions,pos);require(i<len(sc.positions),'unbounded_end')
    boundary(pe,pos,sc.positions[i])
    closure=[]
    if dest:
        ordinary_entry(own,sc.entries,dest)
        require(dest not in handlers,'handler_target')
        closure=checked_closure(dest,sc.edges,sc.hazards)
    reason=REASONS[bool(dest)]
    def literal(x):
        return {'va':hex(x.a),'bytes':x.b.hex(),'form':x.form,'ir':x.ir,'w14_kind':x.kind,'w14_reason':x.why}
    window=[];cur=ps
    while cur<=cl:
        w=sc.rows[cur];window.append(literal(w));cur=w.end
    return (a,root,ps,cl,pos,reason),{'entry':hex(a),'end_exclusive':hex(pos),'reason':reason,'terminal_target':hex(dest) if dest else '', 'slot':q['slot'],'root':hex(root),'resume':q['encoded_resume'],'registration_stores':gap,'registration':window,'body':[literal(x) for x in body], 'prior_terminal':hex(prev.a),'following_start':hex(sc.positions[i]),'direct_owner_closure':[hex(x) for x in closure]}


def tsv(header,rows):
    return (header+'\n'+''.join('\t'.join(str(x) for x in row)+'\n' for row in rows)).encode('ascii')


def build(repo):
    w14=repo/'runs/sho-crt-edges-913311e';w13=repo/'runs/sho-methods-913311e/approved/export';pins={}
    metadata=json.loads(pin(w14/'INDEX.json',INDEX,pins));require(metadata['export']=='runs/sho-methods-913311e/approved/export' and metadata['input_sha256']==IMAGE and metadata['program']['listing']==IR, 'W14 input provenance')
    integ=metadata['integrity'];require(integ['generated/sites.tsv']==SITES,'W14 site provenance')
    catalog=json.loads(pin(w14/'generated/generated.json',integ['generated/generated.json'],pins))['files']
    require(catalog['sites.tsv']==SITES,'catalog site provenance')
    def generated(name):return pin(w14/'generated'/name,catalog[name],pins)
    pe=PE(pin(repo/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE,pins))
    own=Owners(pin(w13/'functions.tsv',OWNERS,pins),generated('functions.tsv'))
    reg_bytes=pin(repo/'runs/sho-effects-913311e/output/CtorProof/registrations.tsv',REG,pins)
    reader=csv.DictReader(io.StringIO(reg_bytes.decode('ascii')),delimiter='\t');require(reader.fieldnames==REGFIELDS,'registration header')
    regs=list(reader);require(len(regs)==855 and all(len({q[k] for q in regs})==len(regs) for k in ('argument','root','registration_call','push','slot','index')), 'duplicate registration provenance')
    keys='tools/offline/checkpoints.tsv';policy=pin(w14/'source'/keys,metadata['source_snapshot'][keys],pins)
    denied={int(q['primary_va'],16) for q in csv.DictReader(io.StringIO(policy.decode('ascii')),delimiter='\t') if q['image']=='sho' and q['if_presented'] in ('gated','unsupported')}
    h=handler_points(pe,generated('program.cpp'));handlers=set.union(*h.values());hpoints=sorted(handlers)
    ir=pin(w13/'indexed/sho.text.jsonl.gz',IR,pins);sites=generated('sites.tsv');sc=Scan(pe,own,regs,ir,sites,denied,handlers)
    require(sc.count==metadata['program']['instructions'] and len(own.fn)==metadata['program']['functions'],'W14 census')
    require(own.fn[ATEXIT][:2]==('_atexit','0') and sc.entries.get(ATEXIT)==('native',0,''), 'registration callee identity')
    dispatch=sc.rows[0x694da1];require(dispatch.a in denied and (dispatch.owner,dispatch.kind,dispatch.why)==(0x694ce9,'stop','offline:crt.constructor_dispatch'),'missing dispatch gate')
    accepted=[];records=[];rejected=[];unsupported={}
    for q in sorted(regs,key=lambda x:int(x['argument'],0)):
        try:row,record=candidate(q,pe,own,sc,handlers,hpoints)
        except Refusal as err:
            rejected.append((q['argument'],q['root'],q['push'],q['registration_call'],str(err)))
            if str(err)!='already_owned':
                # A linear listing up to the first RET/JMP is diagnostic only.
                # It is deliberately NOT an extent for any refused registration.
                obs=[];cur=int(q['argument'],0)
                while (r:=sc.rows.get(cur)) and not r.owner:
                    if r.kind=='stop':obs.append({'va':hex(r.a),'form':r.form,'reason':r.why,'target':hex(r.target) if r.target else ''})
                    cur=r.end
                    if r.form in ('RET','JMP'):break
                unsupported[q['argument']]={'first_refusal':str(err),'listed_prefix_end_not_an_extent':hex(cur),'w14_stops':obs}
        else:accepted.append(row);records.append(record)
    require(all(x[4]<=y[0] for x,y in zip(accepted,accepted[1:])),'competing_proposal_intervals')
    proposed=tsv(PROPOSAL,([*(hex(v) for v in x[:5]),x[5]] for x in accepted))
    exclusions=tsv('entry\troot\tpush\tregistration_call\texclusion',rejected)
    receipt={'status':'PROPOSED_METADATA_ONLY','registration_authorized':False,'dispatch_authorized':False,'generation_authorized':False,'sha256':pins,'registrations':len(regs),'owners':len(own.fn),'sites':sc.count,'handlers':{k:len(v) for k,v in sorted(h.items())},'all_handler_starts':len(handlers),'checkpoint_sites':len(denied),'gated_callees':len(sc.gated_targets),'proposed_sha256':digest(proposed),'exclusions_sha256':digest(exclusions),'accepted':len(accepted),'accepted_reasons':dict(collections.Counter(x[-1] for x in accepted)),'exclusion_reasons':dict(collections.Counter(x[-1] for x in rejected)),'witnesses':records}
    receipt['unsupported_observations']=unsupported
    return proposed,exclusions,receipt


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--repo',type=Path,default=Path.cwd());ap.add_argument('--out',type=Path,required=True);args=ap.parse_args()
    proposed,exclusions,receipt=build(args.repo)
    for filename,data in [('proposed.tsv',proposed),('excluded.tsv',exclusions),('evidence.json',(json.dumps(receipt,indent=2)+'\n').encode('ascii'))]:
        path=args.out/filename
        if not path.exists() or path.read_bytes()!=data:path.write_bytes(data)
    print(json.dumps({k:v for k,v in receipt.items() if k not in ('witnesses','sha256','unsupported_observations')},indent=2))


if __name__=='__main__': main()
