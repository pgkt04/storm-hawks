"""Read only signed catalogs and generated text. No emitter, guest, linker or compiler is invoked."""
import argparse
import ast
import csv
import hashlib
import io
import json
import re
import sys
from bisect import bisect_right
from collections import Counter, defaultdict
from dataclasses import dataclass
from itertools import groupby
from pathlib import Path

BASE = 'runs/sho-gap-methods-913311e'
VIEW = 'runs/sho-detached-methods-913311e'
S = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
C = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
I = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
R = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
P = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
T = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
F = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
PROPOSED = '70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38'
POL = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
M = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
EMITTER = '22dc3a8f9dee3d3e2b2cad77c09e59a50d7794d4809512bb7e319d7d66cfca9f'
HEADER_PCS = {0x694ec8,0x694ed7,0x694edc,0x694ee8,0x694f12,0x694f1d}
FIELDS = 'va size ops owner mnemonic kind target reason'.split()
BAND_INCLUDES = ['#include "'+h+'.hpp"' for h in ('repe_cmpsb','string_step','service','text_calls')]+['namespace whole {']
KERNEL_INCLUDES = ['#include "'+h+'.hpp"' for h in ('header_access','cpu_view','scalar_service','carry_ops','integer_rotate','double_shift','float_convert','wide_integer','conditional_move','window_store','string_step','packed_move','carry_ring','locked_word','scan_swap','time_stamp','trunc_double','packed_math','compare_service','lahf')]+['namespace whole {']
SYMBOL = r'op_([A-Za-z0-9_]+)_([0-9a-f]{16})'
SIG = re.compile(r'(bool|void) ('+SYMBOL+r')\(Client& m,u32 pc((?:,Word p[0-9]+)*)\)')
OPCALL = re.compile(r'('+SYMBOL+r')\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u(?:ll)?)*)\)')
SLOT = re.compile(r'\bp\d+\b|(?<=Step s\(m,pc,)\d+|(?<=s\.reg\()\d+(?=,)|(?<=s\.put\()\d+(?=,)|(?<=m\.xmm\[)\d+(?=\])')


def need(condition, message):
    if not condition:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def readpin(path, digest):
    need(path.absolute()==path.resolve(strict=True) and path.is_file(),'not an ordinary direct file: '+str(path))
    raw = path.read_bytes()
    need(sha(raw) == digest, 'seal: '+str(path))
    return raw


def filepin(path, digest):
    need(path.absolute()==path.resolve(strict=True) and path.is_file(),'not an ordinary direct file: '+str(path))
    with path.open('rb') as f:
        need(hashlib.file_digest(f, 'sha256').hexdigest() == digest, 'seal: '+str(path))


def text(raw):
    need(raw.endswith(b'\n') and all(32 <= c <= 126 or c in (9,10) for c in raw), 'noncanonical ASCII/LF')
    return raw.decode('ascii')


def table(raw, fields=None):
    if fields is not None:
        lines=text(raw).splitlines(); need(lines and lines[0]=='\t'.join(fields),'table header')
        result=[]
        for line in lines[1:]:
            values=line.split('\t'); need(len(values)==len(fields),'table row arity')
            result.append(dict(zip(fields,values)))
        return result
    return list(csv.DictReader(io.StringIO(raw.decode('ascii')),delimiter='\t'))


def selections(raw):
    result = {}
    for item in table(raw, ['entry','ranges']):
        e = int(item['entry'],16)
        spans = [(int(x,16),int(y,16)+1) for x,y in (s.split('-') for s in item['ranges'].split(';'))]
        need(e not in result and e == spans[0][0] and all(a<b for a,b in spans), 'roster span')
        result[e] = spans
    return result


@dataclass
class Packet:
    entry: int
    pc: int
    size: int
    form: str
    ops: list
    widths: bytes
    raw: str

    @property
    def target(self):
        if self.ops:
            tag,_,ins = self.ops[-1]
            if tag in ('CALL','BRANCH','CBRANCH') and ins and ins[0][0]=='ram':
                return ins[0][1]
        return None


def selectors(ops, widths):
    n=0
    for opcode,out,inputs in ops:
        mem = opcode in ('LOAD','STORE')
        if mem:
            need(len(inputs)==(2 if opcode=='LOAD' else 3) and (out is None)==(opcode=='STORE'), 'memory shape')
            need(inputs[0][:2]==['space','ram'] and len(inputs[0])==3 and type(inputs[0][2]) is int and inputs[0][2]==0,'typed selector')
            n+=1
        ordinary=inputs[int(mem):]+([out] if out is not None else [])
        need(all(len(v)==3 and v[0] in ('const','unique','register','ram') and all(type(i) is int for i in v[1:]) and v[2]>0 for v in ordinary),'selector outside input zero')
    need(n==len(widths) and all(1<=w<=8 for w in widths),'selector slice')


def intake(raw, selected):
    rows=[]; last=0; observed=defaultdict(list)
    for line in raw.splitlines():
        e,(pc,size,form,ops),widths,encoded=json.loads(line)
        if e not in selected: continue
        w=bytes.fromhex(widths); selectors(ops,w)
        need(widths==w.hex() and len(bytes.fromhex(encoded))==size and last<=pc,'packet data/order')
        spans=observed[e]
        if spans and last==pc and last==spans[-1][1]: spans[-1][1]=pc+size
        else: spans.append([pc,pc+size])
        last=pc+size
        rows.append(Packet(e,pc,size,form,ops,w,encoded))
    need({e:[tuple(s) for s in spans] for e,spans in observed.items()}==selected,'selected packet coverage')
    return rows


def catalog(raw):
    fns={}; spans=[]
    for r in table(raw):
        e=int(r['entry_va'],16); fns[e]=r['thunk']=='1'
        for span in r['inclusive_ranges'].split(';'):
            a,b=(int(s,16) for s in span.split('-')); spans.append((a,b+1,e))
    spans.sort(); starts=[a for a,_,_ in spans]
    def owner(pc):
        i=bisect_right(starts,pc)-1
        return spans[i][2] if i>=0 and pc<spans[i][1] else 0
    return fns,owner


def call_denial(row, fns, denied):
    if row.pc in denied: return denied[row.pc]
    if row.ops[-1][0]=='CALLIND':
        # All current indirect CALL records are register copies, never static IAT import mentions.
        need(row.target is None and row.raw.startswith('ff') and row.ops[0][0]=='COPY' and row.ops[0][2][0][0]=='register','unreviewed indirect CALL evidence')
        return 'not-near-direct-call'
    need(row.ops[-1][0]=='CALL' and row.target is not None and row.size==5 and row.raw.startswith('e8'),'unreviewed CALL form')
    if row.target not in fns: return 'call-unresolved-entry'
    if row.target in denied: return 'call-offline-boundary'
    if fns[row.target]: return 'call-thunk'
    return 'call-unowned-resume'


def partitions(rows):
    blocks=[]
    for row in rows:
        if not blocks or len(blocks[-1])==512:
            blocks.append([])
        elif (prev:=blocks[-1][-1]).entry!=row.entry or prev.pc+prev.size!=row.pc or (prev.pc>>16)!=(row.pc>>16):
            blocks.append([])
        blocks[-1].append(row)
    return [list(g) for _,g in groupby(blocks,key=lambda b:b[0].pc>>16)]


def active(base, manifest, rows, selected):
    files=manifest['files']; need(files['sites.tsv']==S,'active site chain')
    actual={p.relative_to(base).as_posix() for p in base.rglob('*') if p.is_file()}
    need(actual==set(files)|{'generated.json'},'extra or missing live generated file')
    for name,digest in files.items(): filepin(base/name,digest)
    cmake=(base/'sources.cmake').read_text(encoding='ascii').splitlines()
    paths=[line.removeprefix('  "${CMAKE_CURRENT_LIST_DIR}/').removesuffix('"') for line in cmake[1:-1]]
    need(cmake[0]=='set(WHOLE_SOURCES' and cmake[-1]==')' and all(l==f'  "${{CMAKE_CURRENT_LIST_DIR}}/{p}"' for l,p in zip(cmake[1:-1],paths)) and len(paths)==len(set(paths)) and set(paths)=={n for n in files if n.endswith('.cpp')},'active source closure')
    sites={p.pc for p in rows}; zone={x for p in rows for x in range(p.pc,p.pc+p.size)}
    zone_keys={hex(x).encode() for x in zone}; contacts=[]
    with (base/'sites.tsv').open('rb') as fp:
        need(next(fp).decode().split()==FIELDS,'active ledger shape')
        for line in fp:
            cols=line.rstrip(b'\n').split(b'\t')
            need(cols[0] not in zone_keys,'active row in inspection bytes')
            if cols[6] in zone_keys:
                need(cols[5]==b'stop','active target not held'); contacts.append(line.decode().rstrip('\n'))
    gapmap=table((base/'gaps.tsv').read_bytes()); gaps=[(int(q['start'],16),int(q['end_exclusive'],16)) for q in gapmap]; starts=[a for a,_ in gaps]
    for row in rows:
        i=bisect_right(starts,row.pc)-1; need(i>=0 and row.pc+row.size<=gaps[i][1], 'not unlisted')
    program=(base/'program.cpp').read_bytes(); blocks=re.findall(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&(\w+)\},$',program,re.M)
    entries={int(a,16) for a,_,_,_ in blocks}; need(not entries&zone, 'active block start')
    nums=sorted(zone)
    for a,b,_,_ in blocks:
        i=bisect_right(nums,int(a,16)-1); need(i==len(nums) or nums[i]>=int(b,16),'active block intersects inspection bytes')
    edges=re.findall(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::\w+,\d+,0x[0-9a-f]+,0x[0-9a-f]+)?\},$',program,re.M)
    metrics=json.loads((base/'program.json').read_bytes()); need(len(blocks)==metrics['blocks'] and len(edges)==metrics['kinds']['call']+metrics['kinds']['initializer'],'active arrays parsed incompletely')
    need(not any(set(edge)&zone_keys for edge in edges),'active edge touches scope')
    framepairs=re.findall(rb',FrameAction::\w+,\d+,(0x[0-9a-f]+),(0x[0-9a-f]+)\},$',program,re.M)
    need(len(framepairs)==metrics['verified_frame_edges'] and not any(set(pair)&zone_keys for pair in framepairs),'frame binding touches scope')
    storage=re.findall(rb'^\s*\{(0x[0-9a-f]+)u,0x[0-9a-f]+u,Service::\w+\},$',program,re.M)
    need(storage and not set(storage)&zone_keys,'storage binding touches scope')
    services=table((base/'services.tsv').read_bytes()); switches=table((base/'switches.tsv').read_bytes())
    need(len(services)==metrics['local_effects'] and all(int(row['va'],16) not in zone for row in services),'service binding touches scope')
    for row in switches:
        addresses=[row[k] for k in ('pc','owner','cmp','ja','default','table')]+row['targets'].split(',')
        need(not any(int(v,16) in zone for v in addresses),'switch binding touches scope')
    syms=set((base/'link_symbols.txt').read_text(encoding='ascii').splitlines())
    need(all(f'orphan_{pc:08x}' not in syms and f'part_{pc:08x}' not in syms and f'fn_{pc:08x}' not in syms for pc in sites),'inspection block registered')
    return {'sealed_outputs':len(files),'cmake_listed_cpp':len(paths),'active_blocks':len(blocks),'active_edges':len(edges),'active_frame_edges':len(framepairs),'storage_rules':len(storage),'service_bindings':len(services),'switches':len(switches),'existing_contacts_tsv':contacts,'absent_site_bytes':len(zone)}


def op_use(stmt, row, kind, owner):
    pc,nxt,t=row.pc,row.pc+row.size,row.target
    if row.form=='MOVSD.REP' and kind=='branch':
        need(stmt==f'return branch(0x0,{pc:#x},{nxt:#x},move_string<4>(m,{pc:#x}));','REP transfer'); return None
    if kind=='branch':
        need(t is not None and not owner(t),'detached branch into owned code')
        begin=f'return branch(0x0,{t:#x},{nxt:#x},'; suffix=');'
        need(stmt.startswith(begin) and stmt.endswith(suffix),'branch grammar'); call=stmt[len(begin):-len(suffix)]
    else:
        need(stmt.endswith(';'),'native statement'); call=stmt[:-1]
    match=OPCALL.fullmatch(call); need(match and match[2]==row.form.replace('.','_') and match[4]==hex(pc),'operation/form/PC')
    args=[int(word.rstrip('ul'),16) for word in match[5].split(',')[1:]]
    signed_literals={value for _,_,operands in row.ops for tag,value,_ in operands if tag in ('ram','const')}
    need(len(set(args))==len(args) and set(args)<=signed_literals|{0},'kernel literal has no row-local witness')
    return match[1],len(args),row.size,('bool' if kind=='branch' else 'void'),len(set(args)&signed_literals)


def case(row, site, stmt, fns, owner, denied):
    pc,size,ops,form=row.pc,row.size,row.ops,row.form; kind,reason=site['kind'],site['reason']
    need(tuple(site[k] for k in ('va','size','ops','owner','mnemonic','target'))==(hex(pc),str(size),str(len(ops)),'',form,'' if row.target is None else hex(row.target)),f'ledger mismatches signed packet {pc:#x}')
    need(kind in ('native','branch','ret','stop') and bool(reason)==(kind=='stop'),'authority/denial kind')
    if form=='CALL': need(kind=='stop' and reason==call_denial(row,fns,denied),'CALL not exact held stop')
    if pc in denied: need(kind=='stop' and reason==denied[pc],'site policy lost')
    if form.startswith('J'):
        if row.target is None: need((kind,reason)==('stop','indirect-or-local-branch'),'indirect branch not held')
        elif owner(row.target): need((kind,reason)==('stop','out-of-body-branch'),'outside-owner branch not held')
        else: need(kind=='branch','orphan branch disposition')
    if kind=='stop':
        expected=f'return stop({pc:#x},{json.dumps(form)},{json.dumps(reason)}); // '+json.dumps(ops,ensure_ascii=True,separators=(',',':'))
        need(stmt==expected,'stop or operands changed'); return None
    if kind=='ret':
        need(form=='RET' and row.raw in ('c3','f3c3') or (kind=='ret' and form=='RET' and size==3 and row.raw.startswith('c2')),'ret evidence')
        amount=int.from_bytes(bytes.fromhex(row.raw)[1:],'little') if size==3 else 0
        need(stmt==f'return ret(m,{pc:#x},{size},{amount});','ret grammar'); return None
    need((kind=='branch')==(form.startswith('J') or form=='MOVSD.REP') and form not in ('RET','CALL'),'non-transfer form category')
    return op_use(stmt,row,kind,owner)


class Lines:
    def __init__(self,raw): self.data=text(raw).splitlines(); self.i=0
    def peek(self): return self.data[self.i] if self.i<len(self.data) else None
    def get(self):
        value=self.peek(); need(value is not None,'unexpected source end'); self.i+=1; return value
    def take(self,line): need(self.get()==line,f'expected source line {self.i}: {line[:100]}')
    def prefix(self,seq):
        for line in seq: self.take(line)


def signatures(header):
    m=SIG.fullmatch(header); need(m,'kernel signature'); args=m[5]; n=args.count(','); need(args==''.join(f',Word p{i}' for i in range(n)),'nonconsecutive params')
    return m[2],n,m[1]


def body(lines):
    start=lines.get(); need(start.endswith(' {'),'body opening'); sig=start[:-2]; name,n,typ=signatures(sig); statements=[]
    while lines.peek()!='}':
        s=lines.get(); need(s.startswith('    ') and bool(s[4:]),'kernel body indent'); statements.append(s[4:])
    lines.take('}'); return name,n,typ,tuple(statements)


def baseline_kernels(base):
    known={}; families={}
    for path in sorted((base/'operations').glob('*.cpp')):
        l=Lines(path.read_bytes()); l.prefix(KERNEL_INCLUDES)
        while l.peek()!='}':
            name,n,typ,statements=body(l); need(name not in known,'duplicate canonical kernel'); known[name]=(n,typ,statements)
            families.setdefault((name.rsplit('_',1)[0],shape(statements)),name)
        l.take('}'); need(l.peek() is None,'active kernel suffix')
    return known,families


def shape(statements):
    # Preserve every token except the ordinary Step length, parameter names and GPR/XMM slots.
    # Widths in s.reg/s.put, flags, modes, helper names, operations and statement order stay exact.
    return tuple(SLOT.sub('@',s) for s in statements)


def check_kernel(name,n,typ,stmts,uses,known,families):
    need(name in uses and (n,typ)==(uses[name][0],uses[name][2]),'kernel refs and signature')
    size=uses[name][1]; need(stmts and stmts[0]==f'Step s(m,pc,{size});','ordinary non-header Step and size')
    need(not any(token in line for line in stmts for token in ('HeaderStep','Service::','local_call(','initialize_c(','return call(','Program ','FrameAction::')),'kernel authority')
    ident=sha((f'{size}:Step:'+'\n    '.join(stmts[1:])).encode())[:16]
    need(name.endswith('_'+ident),'kernel body identity')
    if name in known:
        need(known[name]==(n,typ,stmts),'known kernel changed'); return True
    need((name.rsplit('_',1)[0],shape(stmts)) in families,'novel kernel outside known W42 statement family: '+name)
    return False


def verify_source(raw,rows,sites,locs,selected,fns,owner,denied,known,families):
    need(len(rows)==len(sites)==len(locs),'record count')
    l=Lines(raw); allused={}; uses_by_name=defaultdict(list); bands=partitions(rows); idx=0; kinds=Counter(); stops=Counter(); callstops=Counter(); byform=Counter(); crossings=Counter(); membership={x:p.entry for p in rows for x in range(p.pc,p.pc+p.size)}
    literals=Counter()
    for band in bands:
        l.prefix(BAND_INCLUDES); declarations=[]; local={}
        while l.peek() and l.peek().endswith(';'):
            sym,n,typ=signatures(l.get()[:-1]); declarations.append((sym,n,typ))
        for block in band:
            address=block[0].pc; l.prefix([f'Transfer orphan_{address:08x}([[maybe_unused]] Client& m,u32 pc) {{','switch(pc) {'])
            for row in block:
                s=sites[idx]; loc=locs[idx]; idx+=1
                need(loc=={'entry':hex(row.entry),'end':hex(selected[row.entry][-1][1]),'pc':hex(row.pc),'line':str(l.i+1)},f'location {row.pc:#x}')
                l.prefix([f'case {row.pc:#x}:',f'// guest {row.pc:#x} size={row.size} ops={len(row.ops)} kind={s["kind"]}'])
                use=case(row,s,l.get(),fns,owner,denied); kinds[s['kind']]+=1
                if s['kind']=='stop': stops[s['reason']]+=1; byform[(row.form,s['reason'])]+=1
                if row.form=='CALL': callstops[s['reason']]+=1
                if s['kind']=='branch':
                    dest=membership.get(row.target); crossings['same_scope' if dest==row.entry else 'other_inspection_scope' if dest is not None else 'outside_inspection']+=1
                if use:
                    sym,n,size,typ,witnessed=use; need(allused.setdefault(sym,(n,size,typ))==(n,size,typ),'inconsistent kernel use'); local[sym]=(n,typ)
                    literals['argument_words']+=n; literals['signed_typed_source_literals']+=witnessed; literals['other_generated_zero']+=n-witnessed
                    uses_by_name[sym].append(hex(row.pc))
            if s['kind']=='native': l.take(f'return {{0x0,{row.pc+row.size:#x}}};')
            l.prefix(['default: return stop(pc,"dispatch","unaligned instruction");','}','}'])
        need(declarations==[(sym,*local[sym]) for sym in sorted(local)],'band-local kernel prototypes'); l.take('}')
    exact=0; novel={}
    for key,syms in sorted((key,sorted(syms)) for key,syms in group_items(allused).items()):
        l.prefix(KERNEL_INCLUDES)
        for sym in syms:
            name,n,typ,statements=body(l); need(name==sym,'kernel grouping/order'); same=check_kernel(name,n,typ,statements,allused,known,families)
            if same: exact+=1
            else: novel[name]={'prototype_family_witness':families[name.rsplit('_',1)[0],shape(statements)],'sites':uses_by_name[name]}
        l.take('}')
    need(l.peek() is None,'extra source after kernel closure')
    return {'cases':idx,'kinds':dict(kinds),'stop_reasons':dict(stops),'call_stop_reasons':dict(callstops),'stops_by_form':{f'{k}/{r}':n for (k,r),n in sorted(byform.items())},'branches_by_literal_destination':dict(crossings),'bands':len(bands),'blocks':sum(map(len,bands)), 'distinct_kernels':len(allused),'ordinary_step_kernel_call_sites':sum(map(len,uses_by_name.values())),'kernel_literal_witness':dict(literals),'W42_exact_kernel_bodies':exact,'new_kernel_instances_of_W42_family':novel}


def group_items(used):
    groups=defaultdict(list)
    for name in used: groups[name[-16]].append(name)
    return groups


def records(raw):
    def unique(pairs):
        obj={}
        for k,v in pairs:
            need(k not in obj,'duplicate manifest field'); obj[k]=v
        return obj
    return json.loads(raw,object_pairs_hook=unique)


def manifest_contract(raw,files,entries,report):
    expected={'schema':1,'scope':'detached-source-only','runtime_authority':False,'linked':False,'predecessor_index':I,'roster':R,'trial':P,'owners':F,'files':files,'entries':entries,'rows':report['cases'],'kinds':report['kinds'],'stops':report['stop_reasons'],'kernels':report['distinct_kernels']}
    # Serial comparison distinguishes JSON true from 1, false from 0, and 1.0 from 1.
    need(json.dumps(records(raw),sort_keys=True)==json.dumps(expected,sort_keys=True),'manifest claims/digests')


def emitter_contract(raw):
    # Analyze trusted Python source as syntax only. Check the two critical data-flow paths before
    # pinning the complete reviewed source (including other functions, imports and module effects).
    module=ast.parse(raw); defs={n.name:n for n in module.body if isinstance(n,ast.FunctionDef)}
    def calls(tree,name):
        return [n for n in ast.walk(tree) if isinstance(n,ast.Call) and ast.unparse(n.func)==name]
    make,translate=defs['emit'],defs['translate']
    def one(tree,name,arguments):
        sites=calls(tree,name); need(len(sites)==1 and not sites[0].keywords and [ast.unparse(x) for x in sites[0].args]==arguments,'producer contract '+name)
    one(make,'generate.Compiler',['layout','image','policy','generate.import_names(image)'])
    one(make,'gap_packets.load',['BASELINE','roster','ROSTER','image'])
    one(make,'translate',['compiler','packets','spans'])
    loops=[n for n in ast.walk(translate) if isinstance(n,ast.For) and ast.unparse(n.iter)=='records']
    need(len(loops)==1 and isinstance(loops[0].target,ast.Tuple) and [v.id for v in loops[0].target.elts]==['pc','row','widths'],'producer row-local feed')
    one(loops[0],'compiler.add',['pc','row','widths']); one(translate,'compiler.kernels',[])
    need(len(calls(translate,'compiler.end_band'))==2 and len(calls(translate,'compiler.close_block'))==1,'band/scope sealing')
    need(sha(raw)==EMITTER,'producer changed since full static source review')
    return {'source_sha256':EMITTER,'compiler_arguments':['W42 layout','image','policy','IAT names'],'feeds_each_records_row_and_widths_unmodified':True,'signed_semantic_lowerer_invoked_by_verifier':False}


def build_scope(root, release, base):
    snapshot=release['source_snapshot']; need('tools/lift/CMakeLists.txt' in snapshot and release['live_clearance'] is False and release['observed_gameplay'] is False,'wrong build boundary')
    dependencies={p:h for p,h in snapshot.items() if p.startswith('tools/lift/') and (p.endswith(('.hpp','.cpp','.inc')) or p=='tools/lift/CMakeLists.txt')}
    for p,h in dependencies.items(): filepin(root/p,h)
    link_name='checks/physical-link.json'; filepin(base.parent/link_name,release['integrity'][link_name]); return {'live_cmake_cpp_headers_pinned':len(dependencies),'cmake_sha256':dependencies['tools/lift/CMakeLists.txt'],'physical_link_receipt_sha256':release['integrity'][link_name],'link_image_sha256_as_recorded':release['link']['sha256']}


def selector_summary(rows):
    # Include owner label, PC and slice length: a globally identical stream can be misaligned.
    h=hashlib.sha256(); shapes=Counter()
    for r in rows:
        h.update(f'{r.entry:x}\t{r.pc:x}\t{r.widths.hex()}\n'.encode()); shapes[r.widths.hex()]+=1
    return {'signed_per_row_selector_sha256':h.hexdigest(),'per_row_hex_histogram':dict(shapes)}


def verify(args):
    root=args.root.resolve(); base=(root/args.baseline).resolve(); view=root/VIEW
    need(base==(root/BASE/'generated').resolve() and (root/args.roster).resolve()==(view/'inspection.tsv').resolve(),'wrong baseline or roster location')
    need((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha,args.roster_sha)==(S,C,I,R),'unrecognized baseline/index/roster pins')
    release=json.loads(readpin(base.parent/'INDEX.json',args.baseline_index_sha)); m=json.loads(readpin(base/'generated.json',C))
    need(release['integrity']['generated/sites.tsv']==S and release['integrity']['generated/generated.json']==C and m['inputs']['functions']==F and m['inputs']['policy']==POL,'index chain')
    selected=selections(readpin(view/'inspection.tsv',R)); proposed=selections(readpin(base.parent/'proposed.tsv',PROPOSED)); trial=json.loads(readpin(base.parent/'trial/index.json',T))
    need(trial['authorized'] is False and trial['rollback_verified'] is True,'trial authority')
    complete={int(e,16) for e,b in trial['bodies'].items() if b['complete'] and b['contained']}
    need(set(selected)==complete-proposed.keys() and set(selected).isdisjoint(proposed) and set(trial['bodies'])-{hex(e) for e in complete}=={'0x721040'},'roster complement')
    need(all([list(s) for s in spans]==trial['bodies'][hex(e)]['ranges'] for e,spans in selected.items()),'signed span mismatch')
    rows=intake(readpin(base.parent/'trial/packets.jsonl',P),selected); fns,owner=catalog(readpin(base.parent/'export/functions.tsv',F)); policy=table(readpin(root/'tools/offline/checkpoints.tsv',POL))
    denied={int(q['primary_va'],16):'offline:'+q['id'] for q in policy if q['image']=='sho' and q['if_presented'] in ('unsupported','gated')}
    inspected={x for p in rows for x in range(p.pc,p.pc+p.size)}
    need(not inspected&HEADER_PCS and not inspected&denied.keys() and not any(owner(x) for x in inspected),'nonzero authority at detached site')
    for file,digest in m['inputs']['compiler'].items():
        if file.startswith('tools/') and file.endswith('.py'): filepin(root/file,digest)
    calls=Counter(call_denial(r,fns,denied) for r in rows if r.form=='CALL'); bands=partitions(rows)
    report={'baseline_sites_sha256':S,'baseline_catalog_sha256':C,'baseline_index_sha256':args.baseline_index_sha,'roster_sha256':R,'packets_sha256':P,'generator_sha256':m['inputs']['compiler']['tools/lift/whole/generate.py'],'trial_entries':len(trial['bodies']),'published_entries':len(proposed),'inspection_entries':len(selected),'incomplete_wholly_omitted':['0x721040'],'rows':len(rows),'ops':sum(len(r.ops) for r in rows),'bytes':len(inspected),'per_row_selector_bytes':sum(len(r.widths) for r in rows),'selector_value_counts':dict(Counter(w for r in rows for w in r.widths)),'bands':len(bands),'blocks':sum(map(len,bands)),'call_stops_required':dict(calls),'active':active(base,m,rows,selected)}
    report['active'].update(build_scope(root,release,base)); report['selectors']=selector_summary(rows)
    report['required_branch_denials']=[{'pc':hex(p.pc),'target':None if p.target is None else hex(p.target),'reason':'indirect-or-local-branch' if p.target is None else 'out-of-body-branch'} for p in rows if p.form.startswith('J') and (p.target is None or owner(p.target))]
    report['block_starts']=[{'pc':hex(block[0].pc),'entry':hex(block[0].entry),'end':hex(block[-1].pc+block[-1].size)} for band in bands for block in band]
    report['retained_calls']=[{'pc':hex(r.pc),'entry':hex(r.entry),'target':None if r.target is None else hex(r.target),'reason':call_denial(r,fns,denied)} for r in rows if r.form=='CALL']
    if args.post:
        post=(root/args.post).resolve();need(post==(view/'sources').resolve(),'wrong post location')
        need({p.name for p in post.iterdir()}=={'review.cpp','sites.tsv','locations.tsv','manifest.json'} and all(p.is_file() and not p.is_symlink() for p in post.iterdir()),'post inventory')
        manifest_raw=readpin(post/'manifest.json',M); signed_files=records(manifest_raw)['files']
        need(set(signed_files)=={'review.cpp','sites.tsv','locations.tsv'},'post file authorization')
        source,sr,lr=(readpin(post/k,signed_files[k]) for k in ('review.cpp','sites.tsv','locations.tsv')); text(sr);text(lr)
        sites=table(sr,FIELDS); locs=table(lr,['entry','end','pc','line']); known,families=baseline_kernels(base)
        for file in ('tools/lift/sitefast.py','tools/lift/bindings.py','tools/lift/gap_packets.py'): filepin(root/file,release['source_snapshot'][file])
        report['emitter_contract']=emitter_contract((root/'tools/lift/whole/detached.py').read_bytes())
        report['post']=verify_source(source,rows,sites,locs,selected,fns,owner,denied,known,families)
        report['post_digests']={**signed_files,'manifest.json':M}
        manifest_contract(manifest_raw,signed_files,len(selected),report['post'])
        required=Counter(calls); required.update(q['reason'] for q in report['required_branch_denials']); need(report['post']['stop_reasons']==dict(required),'extra or missing denial')
        report['post']['noncall_stops']=[(s['va'],s['mnemonic'],s['target'],s['reason']) for s in sites if s['kind']=='stop' and s['mnemonic']!='CALL']
        report['post']['outside_scope_orphan_branches']=[(s['va'],s['target']) for s in sites if s['kind']=='branch' and int(s['target'],16) not in inspected]
    return report


def main():
    p=argparse.ArgumentParser(description=__doc__,allow_abbrev=False)
    for name in ('root','baseline','roster'): p.add_argument('--'+name,type=Path,required=True)
    for name in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','roster-sha'): p.add_argument('--'+name,required=True)
    p.add_argument('--post',type=Path)
    try: print(json.dumps(verify(p.parse_args()),indent=2,sort_keys=True))
    except (ValueError,KeyError,IndexError,TypeError,OSError) as exc: sys.exit('Rejected: '+str(exc))


if __name__=='__main__': main()
