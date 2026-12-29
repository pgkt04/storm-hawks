"""Static named-root edge and source receipts. Reads original inputs as inert bytes only."""
import argparse
from array import array
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
import csv
from functools import lru_cache
import hashlib
import io
import json
from pathlib import Path
import re

I45 = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
H48 = 'd8b3076b0a0e2a749b78ed83f044cf99d8df463af1d5ccd2dc1118b35e4c71ed'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
ORIGINAL = '3cd4b5814f2fc99faf08216fca308a83910ca3cc790d77d04332f3a44818353f'
POLICY = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
FIELDS = ('va','size','ops','owner','mnemonic','kind','target','reason')
ARMS = frozenset('JA JAE JB JBE JC JCXZ JECXZ JE JG JGE JL JLE JNA JNAE JNB JNBE JNC JNE JNG JNGE JNL JNLE JNO JNP JNS JNZ JO JP JPE JPO JS JZ LOOP CMPSB.REPE MOVSB.REP MOVSD.REP STOSW.REP STOSD.REP LOOPE LOOPNE LOOPNZ LOOPZ'.split())
WIN = {0x694e24:0x694ce9}
CFG = {0x401600:0x4014b0}
SLASH = {0x88f112:0x88f100,0x42f1a3:0x42f170}
PARENTS = {0x403739:{0x404085:0x403f70,0x404e56:0x404e00}, 0x404204:{0x404880:0x4046d0}, 0x7b2495:{0x622119:0x622070}, 0x7b2822:{0x62212f:0x622070}, 0x4014fb:WIN, 0x401531:WIN, 0x4015e8:WIN, 0x4016c4:WIN, 0x42b3c5:CFG, 0x42b3cb:CFG, 0x623e3e:SLASH,0x623e4f:SLASH}
ANCESTRY = {0x694e24:(),0x401600:(WIN,),0x42f1a3:(WIN,{0x401611:0x4014b0})}


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def canonical(obj):
    return (json.dumps(obj,sort_keys=True,separators=(',',':'))+'\n').encode('ascii')


def checked(folder,name,pin):
    file = folder/name
    require(file.is_relative_to(folder) and file == file.resolve(strict=True), 'nonlocal input: '+name)
    data=file.read_bytes()
    require(digest(data)==pin, 'input SHA mismatch: '+str(file))
    return data


def table(data):
    return csv.DictReader(io.StringIO(data.decode('utf-8-sig'),newline=''),delimiter='\t')


class SiteIndex:
    """Only site offsets and starts are indexed; the original row is authoritative."""
    def __init__(self, raw, switches):
        self.raw=raw
        self.switches=switches
        self.keys=array('I'); self.offset=array('I'); self.found=set()
        lines=io.BytesIO(raw)
        require(lines.readline().decode('utf-8-sig').rstrip('\r\n').split('\t') == list(FIELDS),'site header')
        pos=lines.tell(); end=0; tables=set()
        for line in lines:
            v,z,_=line.split(b'\t',2); pc=int(v,16); size=int(z)
            require(pc>=end and 1<=size<=15 and pc+size<=1<<32,'site order/width')
            end=pc+size
            if b'\tswitch\t' in line: tables.add(pc)
            self.keys.append(pc); self.offset.append(pos); pos+=len(line)
        require(tables==set(switches),'switch domain')

    @lru_cache(maxsize=32768)
    def get(self,pc):
        i=bisect_left(self.keys,pc)
        if i==len(self.keys) or self.keys[i]!=pc: return None
        self.found.add(pc)
        start=self.offset[i]; end=self.raw.index(b'\n',start)
        words=next(csv.reader([self.raw[start:end].decode('ascii')],delimiter='\t'))
        row=dict(zip(FIELDS,words,strict=True))
        if pc in self.switches:
            row['targets']=tuple(int(v,16) for v in self.switches[pc]['targets'].split(','))
        return row


def call_identity(get,pc,owner,target):
    s=get(pc)
    return bool(s and s['kind']=='call' and s['size']=='5' and s['owner']==hex(owner) and s['target']==target)


def parent_ok(get,row,frames,allowed):
    if not frames: return False
    call=frames[-1]-5
    outer=ANCESTRY.get(call)
    if outer is not None and len(frames)!=len(outer)+1: return False
    if call==0x62212f:
        if len(frames)<3: return False
        outer=({0x6237e6:0x6236e0},{0x623572:0x6234c0})
    dst=row['owner']
    for ret,group in zip(reversed(frames),(allowed,*reversed(outer or ()))):
        pc=ret-5
        if pc not in group or not call_identity(get,pc,group[pc],dst): return False
        dst=hex(group[pc])
    return True


def classify(get,policy,pc,frames):
    """Return either one original barrier, or an ordered list of labelled graph arcs.
    All integers below are static file addresses, extents or saved caller labels.
    """
    s=get(pc); require(s and s['owner'],'unowned or missing graph state')
    k=s['kind']; form=s['mnemonic']; after=pc+int(s['size']); t=int(s['target'],16) if s['target'] else None
    p=policy.get(pc); cut=None; arcs=[]; override=None
    if p is not None and p['if_presented']!='reached': cut=('policy-'+p['if_presented'],None)
    elif k=='stop': cut=('emitted-stop',None)
    elif k=='native' and form=='RDTSC':
        cut=('missing-cpu-feature',None); override='guest timestamp counter absent'
    elif k=='initializer':
        if (pc,t,after)!=(0x694d78,0x695734,0x694d7d): cut=('unknown-table',t)
        else: arcs.append(('call',0x694ec8,frames+(after,)))
    elif k=='ret':
        if frames:
            if (pc,frames[-1])==(0x694fa9,0x694d7d): arcs.append(('call',0x6958aa,frames))
            arcs.append(('resume',frames[-1],frames[:-1]))
    elif k=='service' and pc==0x68b5d2 and not (
        len(frames)>=2 and call_identity(get,frames[-2]-5,frames[-2]-10,hex(frames[-1]-75)) and
        call_identity(get,frames[-1]-5,frames[-1]-75,hex(0x68b550))):
        cut=('missing-parent' if len(frames)<2 else 'wrong-parent',None)
        override='requires paired constructor callers and retired first scalar'
    elif k in ('service','bind','invoke') and pc in PARENTS and not parent_ok(get,s,frames,PARENTS[pc]):
        cut=('wrong-parent' if frames else 'missing-parent',None)
        override='requires caller '+' or '.join(map(hex,PARENTS[pc]))
    elif k in ('native','service','data','bind','invoke'): arcs.append(('fallthrough',after,frames))
    elif k=='switch': arcs.extend(('branch',target,frames) for target in s['targets'])
    elif k in ('call','branch') and t is None: cut=('indirect-'+k,None)
    elif k=='call': arcs.append(('call',t,frames+(after,)))
    elif k=='branch':
        if form.upper() in ARMS: arcs.extend([('fallthrough',after,frames),('branch',t,frames)])
        elif form.upper()=='JMP': arcs.append(('branch',t,frames))
        else: cut=('unknown-branch-form',None)
    else: raise ValueError('unknown kind '+k)
    return s,cut,override,arcs


def bad_arc(get,source,kind,d):
    dest=get(d)
    if dest is None: return 'unlisted-'+kind
    if kind=='call' and dest['owner']!=hex(d): return 'not-function-entry'
    if kind in ('branch','fallthrough') and source['owner']!=dest['owner']:
        if not (kind=='branch' and source['mnemonic']=='JMP' and dest['owner']==hex(d)):
            return 'cross-owner-'+kind
    return None


def report(get,policy,root,stats,limit=2000,depth=32):
    require(limit>=1 and depth>=1,'nonpositive search bounds')
    require(get(root) is not None and get(root)['owner']==hex(root),'root is not an original entry')
    # An insertion-ordered vector is both the BFS queue and immutable predecessor table.
    nodes=[(root,(),-1,0,'root')]; seen={(root,()):0}; cuts={}; bounds=Counter()
    same_pc={root}; metrics=stats['graph']; kinds=stats['path_arcs']; path_pcs=stats['path_pcs']
    for ix,(pc,frames,parent,steps,via) in enumerate(nodes):
        raw,instant,reason,arcs=classify(get,policy,pc,frames)
        def cut(cause,d):
            key=(pc,cause,d)
            if key in cuts:
                metrics['duplicate-cut-keys']+=1; return
            trail=[]; psi=ix
            while psi>=0:
                label,pending,prev,_,typ=nodes[psi]; trail.append(hex(label)); path_pcs.add(label)
                if prev>=0:
                    kinds[typ]+=1
                    if typ=='resume':
                        caller_pc,caller_stack,*_=nodes[prev]
                        require(get(caller_pc)['kind']=='ret' and caller_stack[-1]==label and pending==caller_stack[:-1],'unmatched resume label')
                psi=prev
            trail.reverse()
            require(trail[0]==hex(root) and trail[-1]==hex(pc) and len(trail)==steps+1,'path endpoints')
            row=dict(raw,steps=steps,cause=cause,destination=hex(d) if d is not None else None,
                     pending_resumes=list(map(hex,frames)),checkpoint=policy[pc]['id'] if pc in policy else None,path=trail)
            if reason is not None: row['reason']=reason
            cuts[key]=row
        if instant: cut(*instant)
        for typ,d,pending in arcs:
            bad=bad_arc(get,raw,typ,d)
            if bad is not None: cut(bad,d); continue
            pair=(d,pending)
            if pair in seen:
                metrics['repeated-state-edges']+=1; continue
            if len(pending)>depth: bounds['depth']+=1; continue
            if len(nodes)>=limit: bounds['states']+=1; continue
            if d in same_pc: metrics['same-pc-different-stack']+=1
            same_pc.add(d); seen[pair]=len(nodes); nodes.append((d,pending,ix,steps+1,typ))
    ordered=sorted(cuts.values(),key=lambda s:(s['steps'],int(s['va'],16),s['cause']))
    for rank,row in enumerate(ordered,1): row['rank']=rank
    metrics['states']+=len(nodes); metrics['cuts']+=len(ordered); metrics['truncated-roots']+=bool(bounds)
    return dict(states=len(nodes),max_states=limit,max_depth=depth,truncated=bool(bounds),cut_edges=dict(bounds),first_stops=ordered)


def verify_path(get,policy,root,row):
    """Check each printed hop forward against the original row, without the BFS predecessor vector."""
    labels=row['path']; require(labels and labels[0]==hex(root) and labels[-1]==row['va'] and len(labels)==row['steps']+1,'claimed endpoints or count')
    frames=(); counts=Counter(); seen={(root,frames)}
    for a,b in zip(labels,labels[1:]):
        pc=int(a,16); d=int(b,16); require((a,b)==(hex(pc),hex(d)),'noncanonical path label')
        s,cut,_,arcs=classify(get,policy,pc,frames)
        require(cut is None,'path continues through original barrier '+a)
        choices=[(t,f) for t,v,f in arcs if v==d and bad_arc(get,s,t,v) is None]
        require(choices and len({f for t,f in choices})==1,'no continuous original label edge '+a+' -> '+b)
        kind,nxt=choices[0]
        if kind=='resume': require(s['kind']=='ret' and frames and frames[-1]==d and frames[:-1]==nxt,'different caller resume')
        elif kind=='call' and s['kind'] in ('call','initializer'): require(nxt==frames+(pc+int(s['size']),),'missing caller label')
        else: require(nxt==frames,'branch/callback changed caller labels')
        frames=nxt; counts[kind]+=1
        require((d,frames) not in seen,'repeated identical path state');seen.add((d,frames))
    require(row['pending_resumes']==list(map(hex,frames)),'wrong final caller labels')
    pc=int(row['va'],16); s,direct,override,arcs=classify(get,policy,pc,frames)
    causes={direct} if direct else {(bad_arc(get,s,t,d),d) for t,d,_ in arcs if bad_arc(get,s,t,d)}
    reason=row['cause']; dest=row['destination']; require((reason,int(dest,16) if dest is not None else None) in causes,'not an original barrier at '+row['va'])
    raw=dict(s)
    if override is not None: raw['reason']=override
    require(all(row[k]==v for k,v in raw.items()),'raw stop receipt changed '+row['va'])
    require(row['checkpoint']==(policy[pc]['id'] if pc in policy else None),'checkpoint mismatch')
    return counts


def stats():
    return dict(graph=Counter(),path_arcs=Counter(),path_pcs=set())


def switches_checked(idx,switches):
    for pc,r in switches.items():
        j=int(r['ja'],16); c=int(r['cmp'],16)
        require(c+3==j and j+int(idx.get(j)['size'])==pc,'detached default guard')
        for v,k,form,target,size in [(c,'native','CMP','',3),(j,'branch','JA',r['default'],pc-j),(pc,'switch','JMP','',7)]:
            s=idx.get(v); require((s['owner'],s['kind'],s['mnemonic'],s['target'],s['size'])==(r['owner'],k,form,target,str(size)) and not s['reason'],'switch raw guard receipt')
        for t in [int(r['default'],16),*idx.get(pc)['targets']]:
            require(idx.get(t)['owner']==r['owner'],'unowned switch destination')


CALL=re.compile(r'(op_\w+_[0-9a-f]{16})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u(?:ll)?)*)\)')
OWNER=re.compile(rb'^(?:// [^\n]* \(entry (0x[0-9a-f]+)\)|Transfer orphan_[0-9a-f]+\([^\n]+)$',re.M)


INLINE={'MOVSD.REP':'move_string<4>','MOVSB.REP':'move_string<1>','STOSD.REP':'store_string<4>',
         'STOSW.REP':'store_string<2>','CMPSB.REPE':'compare_string_byte'}
CELLS={0x694de2:(0x694ce9,'load_command_cell'),0x401751:(0x401750,'load_npos_cell'),0x4017c1:(0x4017c0,'load_npos_cell'),
        0x401821:(0x401820,'load_npos_cell'),0x8974b0:(0x8974b0,'load_npos_cell')}


def check_statement(r,text,defs,services,switches,branch_owner):
    # Bind the exact original operation identity, all literal operand spellings,
    # and the first-statement PC. Never evaluate an operand or body.
    va=r['va']; pc=int(va,16); after=hex(pc+int(r['size'])); owner=r['owner']; k=r['kind']; target=r['target']; mn=r['mnemonic']
    statement=text.partition(' // ')[0]; match=CALL.search(statement)
    if k=='branch' and mn in INLINE:
        helper=INLINE[mn]; require(target==va and statement==f'return branch({owner or "0x0"},{target},{after},{helper}(m,{va}));','inline branch label '+va)
        return helper,''
    if k in ('native','branch'):
        require(match is not None and match[2]==va,'operation PC '+va)
        symbol=match[1]; require(symbol.rsplit('_',1)[0]=='op_'+mn.replace('.','_'),'operation mnemonic '+va)
        require(defs.get(symbol)==('bool' if k=='branch' else 'void',match[3].count(',')),'missing or wrong operation definition '+va)
        expected=(match[0]+';' if k=='native' else f'return branch({branch_owner},{target},{after},{match[0]});')
        require(statement==expected,'literal operation/branch statement '+va)
        return symbol, match[3]
    if k=='call': correct=statement==f'return call(m,{owner},{va},{target},{after});'
    elif k=='initializer': correct=statement==f'return initialize_c(m,{owner},{va},{target},{after});'
    elif k=='ret': correct=re.fullmatch(rf'return ret\(m,{va},{r["size"]},[0-9]+\);',statement)
    elif k=='stop': correct=statement==f'return stop({va},{json.dumps(mn)},{json.dumps(r["reason"])});'
    elif k=='switch':
        s=switches[pc]; correct=statement==f'return table_branch<{s["targets"]}>(m,{va},{owner},{s["reg"]});'
    elif k=='service': correct=statement==f'local_call(m,{va},Service::{services[va]});'
    elif k in ('bind','invoke'):
        start=rf'text_calls::{k}\(m,{owner},{va},'; address=r'0x[0-9a-f]+'
        label=va if k=='bind' else address
        desc=rf'text_calls::Definition\{{{owner},{label},{address},[0-9]+\}}'
        if k=='invoke': desc=rf'text_calls::Use\{{{desc},{va}\}}'
        correct=re.fullmatch(start+desc+r'\);',statement)
    elif k=='data':
        original=CELLS.get(pc)
        correct=(original and owner==hex(original[0]) and (r['size'],r['ops'],mn,target)==('5','1','MOV','') and statement==f'{original[1]}(m,{va});')
    else: raise ValueError('unknown physical case '+va)
    require(correct and match is None,'physical '+k+' at '+va+': '+statement[:160]); return None


def physical(folder,catalog,idx,wanted,gen,services,switches,domain):
    manifest=json.loads(checked(folder,'source-manifest.json',catalog['source_manifest']))
    require(manifest['snapshot_index_sha256']==I45 and manifest['live_clearance'] is False,'source receipt')
    def code(name):
        pin=gen['files'][name.removeprefix('generated/')]; require(manifest['files'][name]==pin,'W45/compiler identity '+name)
        return checked(folder,name,pin)
    def review(name): return checked(folder/'review',name,catalog['files'][name])
    for fname,names in [('string_step.hpp',('move_string','store_string')),('repe_cmpsb.hpp',('compare_string_byte',))]:
        name='tools/lift/whole/'+fname; body=checked(folder,name,manifest['files'][name])
        for helper in names:
            require(body.count(('bool '+helper+'(pcode::integer::Machine& m, pcode::u32 pc) {').encode('ascii'))==1,'inline definition '+helper)
    kpaths=defaultdict(list)
    for row in table(review('kernels.tsv')):
        if row['domain']=='active': kpaths[row['path']].append(row)
    defs={}; prototypes={}
    require(set(kpaths)=={'generated/'+k for k in gen['files'] if k.startswith('operations/')},'active operation source set')
    for name,rows in kpaths.items():
        lines=code(name).decode('ascii').splitlines()
        for r in rows:
            sym=r['symbol']; lo,hi=int(r['line']),int(r['end']); require(0<lo<hi<=len(lines) and lines[hi-1]=='}','definition extent '+sym)
            m=re.fullmatch(r'(void|bool) '+re.escape(sym)+r'\(Client& m,u32 pc((?:,Word p[0-9]+)*)\) \{',lines[lo-1]); require(m and sym not in defs,'definition identity '+sym)
            defs[sym]=(m[1],m[2].count(',')); prototypes[sym]=(lines[lo-1][:-2]+';').encode('ascii')
    cpp_bands={k.removesuffix('.cpp') for k in gen['files'] if k.startswith('bands/') and k.endswith('.cpp')}
    require(cpp_bands=={k.removesuffix('.tsv') for k in catalog['files'] if k.startswith('bands/') and k.endswith('.tsv')},'physical band domain')
    rawrows=csv.DictReader(io.TextIOWrapper(io.BytesIO(idx.raw),encoding='ascii',newline=''),delimiter='\t')
    kinds=Counter(); symbols=set(); receipt=hashlib.sha256(); cases=0; allkinds=Counter(); allsymbols=set(); ownerless=0
    sym_counts=Counter(); tail_jumps=0; entries={}; spans={}
    reg=re.compile(rb'^\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((?:fn|part|orphan)_[0-9a-f]{8})\},$',re.M)
    for m in reg.finditer(code('generated/program.cpp')):
        pc,hi,owner=(int(v,16) for v in m.groups()[:3]); label=m[4].decode('ascii')
        require(pc<hi and pc not in spans and int(label.split('_')[1],16)==pc,'block registry')
        spans[pc]=(hi,owner,label)
    span_count=len(spans); cursor=0; stop=0; span_owner=None
    for base in sorted(cpp_bands):
        source=code('generated/'+base+'.cpp'); lines=source.splitlines(keepends=True)
        decl={}; used=set(); expected_case_lines=iter(i for i,text in enumerate(lines,1) if text.startswith(b'case '))
        for match in re.finditer(rb'^(?:void|bool) (op_\w+_[0-9a-f]{16})\([^\n]*\);$',source,re.M):
            sym=match[1].decode('ascii');require(sym not in decl and prototypes.get(sym)==match[0],'physical kernel declaration '+sym); decl[sym]=defs[sym]
        owners=[(m.start(),m[1].decode('ascii') if m[1] else '') for m in OWNER.finditer(source)]
        owner_offsets=[a for a,b in owners]; offsets=array('I',[0]); pos=0
        for line in lines: pos+=len(line); offsets.append(pos)
        rows=table(review(base+'.tsv')); require(rows.fieldnames==[*FIELDS,'line'],'physical band schema')
        for row in rows:
            pc=int(row['va'],16)
            n=int(row.pop('line')); raw=next(rawrows)
            require(row==raw and next(expected_case_lines)==n,'line-enriched row is not original '+row['va'])
            if cursor==stop:
                stop,span_owner,label=spans.pop(pc); cursor=pc
                require(lines[n-2]==b'switch(pc) {\n' and lines[n-3]==f'Transfer {label}([[maybe_unused]] Client& m,u32 pc) {{\n'.encode('ascii'),'block label '+row['va'])
                if label.startswith('fn_'):
                    require(pc==span_owner,'wrong function label owner'); entries[row['va']]=n
            require(cursor==pc and pc+int(row['size'])<=stop and span_owner==int(row['owner'] or '0',16),'physical program block member '+row['va'])
            cursor+=int(row['size'])
            oi=bisect_right(owner_offsets,offsets[n-1])-1
            require(oi>=0 and owners[oi][1]==row['owner'],'physical owner '+row['va'])
            va=row['va']; expect=(f'case {va}:',f'// guest {va} size={row["size"]} ops={row["ops"]} kind={row["kind"]}')
            require(tuple(line.decode('ascii').rstrip('\r\n') for line in lines[n-1:n+1])==expect,'case or guest receipt '+va)
            dest_owner=(idx.get(int(row['target'],16))['owner'] or '0x0') if row['kind']=='branch' else None
            tail_jumps+=int(row['kind']=='branch' and row['mnemonic']=='JMP' and dest_owner!=(row['owner'] or '0x0'))
            op=check_statement(row,lines[n+1].decode('ascii').rstrip('\r\n'),decl,services,switches,dest_owner)
            if op:
                allsymbols.add(op[0]);sym_counts['operation' if op[0] in decl else 'inline']+=1
                if op[0] in decl: used.add(op[0])
            allkinds[row['kind']]+=1; ownerless+=not bool(row['owner'])
            if pc in wanted:
                wanted.remove(pc)
                if op: symbols.add(op[0])
                receipt.update((base+':'+str(n)+'\n').encode('ascii')); receipt.update(b''.join(lines[n-1:n+2])); kinds[row['kind']]+=1; cases+=1
        require(not (set(decl)^used) and next(expected_case_lines,None) is None,'extra case label or unused declaration')
    require(not wanted and next(rawrows,None) is None and cursor==stop and not spans,'missing physical cases or unbound blocks')
    eligible={va for va,r in domain.items() if r['status']=='entry'}
    require(entries.keys() & domain.keys()==eligible and all(entries[va]==int(domain[va]['active']) for va in eligible),'named physical entry-line set')
    require(set(defs)<=allsymbols,'unreferenced generated operation')
    return dict(cases=cases,case_kinds=kinds,active_definitions=len(defs),case_operations=len(symbols),case_receipt_sha256=receipt.hexdigest(),
                all_cases=sum(allkinds.values()),all_case_kinds=allkinds,all_case_operations=len(allsymbols),all_cases_without_owner=ownerless,source_bands=len(cpp_bands),
                program_blocks=span_count,original_functions=len(entries),operation_sites=sym_counts['operation'],inline_string_sites=sym_counts['inline'],cross_owner_tail_jumps=tail_jumps)


def run(args):
    base=(args.root/args.baseline).resolve(strict=True); snap=(args.root/args.snapshot).resolve(strict=True)
    require(args.snapshot_sha==I45 and args.baseline_sha==H48,'unknown sealed inputs')
    index=json.loads(checked(snap,'INDEX.json',I45)); generated=json.loads(checked(snap,'generated/generated.json',index['integrity']['generated/generated.json']))
    require(index['live_clearance'] is False and index['observed_gameplay'] is False,'W45 authority')
    orig=index['source_snapshot']; require(orig['tools/lift/startup.py']==ORIGINAL and orig['tools/offline/checkpoints.tsv']==POLICY,'original policy/source link')
    checked(snap,'source/tools/lift/startup.py',ORIGINAL)
    policy={}
    for row in table(checked(snap,'source/tools/offline/checkpoints.tsv',POLICY)):
        require(row['if_presented'] in ('gated','unsupported','reached'),'invalid policy')
        if row['image']=='sho':
            pc=int(row['primary_va'],16);require(pc not in policy,'duplicate checkpoint');policy[pc]=row
    def data(name): return checked(snap/'generated',name,generated['files'][name])
    require(generated['files']['sites.tsv']==SITES,'sites seal')
    switches={int(r['pc'],16):r for r in table(data('switches.tsv'))}; services={r['va']:r['service'] for r in table(data('services.tsv'))}
    idx=SiteIndex(data('sites.tsv'),switches); switches_checked(idx,switches)
    cat=json.loads(checked(base,'review/catalog.json',H48)); require(cat['linked_index']==I45,'W48 link')
    rows=list(table(checked(base/'review','targets.tsv',cat['files']['targets.tsv'])))
    domain={r['target']:r for r in rows}; counts=Counter(r['status'] for r in rows)
    require(len(domain)==len(rows) and counts=={'entry':997,'unowned':653,'data':97,'gap':96},'named domain')
    s=stats(); roots={}
    for va,r in domain.items():
        if r['status']=='entry':
            require(r['owner']==va and va==hex(int(va,16)),'entry status'); roots[va]=report(idx.get,policy,int(va,16),s)
    obj=dict(schema=1,scope='named-static-frontiers',linked_index=I45,runtime_authority=False,observed_gameplay=False,roots=roots)
    expected=canonical(obj); active=base; actual=cat
    forward=Counter(); causes=Counter(); limits=Counter(); other_cuts=[]; best_return=None; resumed=duplicate_pc=over_eight=0
    for v,part in roots.items():
        limits.update(part['cut_edges']); over_eight+=len(part['first_stops'])>8
        for cut in part['first_stops']:
            kinds=verify_path(idx.get,policy,int(v,16),cut); forward.update(kinds); causes[cut['cause']]+=1
            duplicate_pc+=len(set(cut['path']))<len(cut['path'])
            if cut['cause']!='emitted-stop':
                other_cuts.append(dict(root=v,rank=cut['rank'],pc=cut['va'],steps=cut['steps'],cause=cut['cause'],checkpoint=cut['checkpoint'],
                                       site_reason=idx.get(int(cut['va'],16))['reason'],reason=cut['reason'],pending_resumes=cut['pending_resumes'],path_sha256=digest(canonical(cut['path']))))
            if kinds['resume']:
                resumed+=1; order=(cut['steps'],int(v,16),int(cut['va'],16),cut['rank'])
                if best_return is None or best_return[0]>order:
                    best_return=(order,dict(root=v,cut=cut,edge_counts=kinds))
    require(forward==s['path_arcs'],'independent forward/backward edge counts disagree')
    if args.post is not None:
        active=(args.root/args.post).resolve(strict=True); actual=json.loads(checked(active,'review/catalog.json',args.post_sha))
        require((actual['linked_index'],actual['source_manifest'])==(cat['linked_index'],cat['source_manifest']) and actual['runtime_authority'] is False and actual['observed_gameplay'] is False,'post authority/link')
        require(actual['files'].keys()==cat['files'].keys()|{'frontiers.json'} and all(actual['files'].get(k)==v for k,v in cat['files'].items() if k!='query.py'),'post physical review inventory or receipts changed')
        candidate=checked(active/'review','frontiers.json',actual['files']['frontiers.json']); require(candidate==expected,'noncanonical, incomplete or different frontier/cut/path')
    physical_report=physical(active,actual,idx,set(idx.found),generated,services,switches,domain)
    return dict(mode='post' if args.post else 'pre',named_statuses=counts,graph=s['graph'],path_arcs=s['path_arcs'],unique_path_pcs=len(s['path_pcs']),physical=physical_report,
                cut_causes=causes,limit_edges=limits,roots_over_eight_cuts=over_eight,paths_with_repeated_pc=duplicate_pc,paths_with_matched_resume=resumed,
                other_cuts=other_cuts,shortest_resume_witness=best_return[1] if best_return else None,
                frontiers_sha256=digest(expected),frontiers_bytes=len(expected),runtime_authority=False,observed_gameplay=False)


if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--root',type=Path,required=True)
    for p in ('baseline','snapshot','post'):
        parser.add_argument('--'+p,type=Path,required=p!='post');parser.add_argument('--'+p+'-sha',required=p!='post')
    a=parser.parse_args();require((a.post is None)==(a.post_sha is None),'supply --post and --post-sha together');print(json.dumps(run(a),sort_keys=True))
