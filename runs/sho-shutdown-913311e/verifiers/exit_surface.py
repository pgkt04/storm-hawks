"""Static W16 shutdown-owner companion. No import/execution of project, PE or generated code.
Census envelopes are not extents. A zero findings count is not approval for a callback.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict, deque
import csv
import hashlib
import io
import json
from itertools import zip_longest
from pathlib import Path
import re
import struct
import sys

RUN = Path('runs')
W16 = RUN/'sho-machine-ops-913311e'
W13 = RUN/'sho-methods-913311e/approved/export/functions.tsv'
W12 = RUN/'sho-effects-913311e/output/CtorProof/registrations.tsv'
IMAGE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
REG_SHA = '7fbd825aa980f7b4f53d5a196978f73b2e29d123b052143bd92cffa2cd517aa2'
OWNER_SHA = 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b'
POLICY_SHA = '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'
PIN = {
    'sites.tsv': 'f0840ae302d126474ba7eb7bd94a0fe62f6f366d20f27198be79ff33eadf758a',
    'functions.tsv': '3b4512e1b41e9f931f8c1f892d1921bb5d909664094c713050f42921cda88668',
    'program.cpp': '0229892d6dd2b58ae5b54c1228c68d7ff9e304f3ea7de13de7de4959af82a1cc',
    'services.tsv': 'fd0cef7f9113cc7e74cb6b54b795334161ae276159b59670553bcd459c3f1e5b',
    'gaps.tsv': '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87',
    'unlisted.bin': 'f13f15fa58ed1a4f5091bd2f3730efa70e12616b1b8baa41fb95ec0d67d1c884',
    'image_data.cpp': 'a7dbfbab21a64d6cd4de0adff8018f000f62f8f2d1dfc009ee5c4e35d4435c19',
    'image_data.json': 'a9d47ed1f6ba3c21ff24174dc4de3de5c4b16e15c80d85da29a4422d68f882f8',
    'guest_command.hpp': '728e51629ee2257c0568303379d84d0106272921694766d4b01d19ff4121e3f4',
    'observed_header_fields.hpp': 'e69e2542bbe887c8173b78ce6ac659a2a70984e1ae012628ea43510ea677c4d5',
    'vfs_bootstrap_catalog.hpp': '8ff4f2cce3c2c678688e9e146d49bcc323541f2d89e4e8e8fe7ace6ad6ca6520',
}
SITES = 'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
MANIFEST = 'entry root push registration_call end_exclusive reason'.split()
ROLES = {'bind','invoke','initializer','data','service'}
BASE, TEXT = 0x400000, (0x401000, 0x8a37f7)
H = r'0x[0-9a-f]+'
BLOCK = re.compile(r'\{('+H+'),('+H+'),('+H+r'),&(fn|part|orphan)_([0-9a-f]{8})\},')


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def filehash(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def tab(raw):
    return csv.DictReader(io.StringIO(raw.decode('ascii'), newline=''), delimiter='\t')


def asnum(s):
    return int(s, 16) if s else 0


def canon(s):
    n = int(s, 16)
    require(n > 0 and s == hex(n), 'noncanonical address: '+s)
    return n


def members(raw):
    out = {}
    for r in tab(raw):
        k = asnum(r['entry_va'])
        require(k not in out and r['thunk'] in ('0','1'), 'duplicate or malformed function entry')
        out[k] = tuple(r[x] for x in ('name','thunk','name_source','body_byte_count','inclusive_ranges'))
    return out


class PE:
    def __init__(self, raw):
        self.raw = raw
        hdr = self.unpack(60, 'I')[0]
        opt = hdr+24
        self.config_rva = self.unpack(opt+96+8*10, 'I')[0]
        secs = opt+self.unpack(hdr+20, 'H')[0]
        self.sections = {}
        for i in range(self.unpack(hdr+6, 'H')[0]):
            name, vs, rva, size, pos = self.unpack(secs+40*i, '8sIIII')
            self.sections[name.rstrip(b'\0').decode('ascii')] = (BASE+rva,min(vs,size),pos)

    def unpack(self, pos, fmt):
        return struct.unpack_from('<'+fmt, self.raw, pos)

    def words(self, va, n):
        for lo, size, offset in self.sections.values():
            if lo <= va and va+4*n <= lo+size:
                return self.unpack(offset+va-lo, str(n)+'I')
        raise ValueError(f'{va:#x}: not initialized image words')

    def handlers(self, program):
        out = defaultdict(set)
        def record(va, kind):
            if TEXT[0] <= va < TEXT[1]: out[va].add(kind)
        cfg = BASE+self.config_rva
        require(self.words(cfg,1)[0]>=72, 'short PE32 load config')
        table, count = self.words(cfg+64,2)
        for rva in self.words(table,count): record(BASE+rva,'SafeSEH')
        lo,size,pos = self.sections['.text']
        for m in re.finditer(rb'\x68(....)\x64\xa1\0\0\0\0', self.raw[pos:pos+size], re.S):
            record(int.from_bytes(m[1],'little'),'FS-install')
        lo,size,_ = self.sections['.rdata']
        for i, magic in enumerate(self.words(lo,size//4)):
            if 0x19930520 <= magic <= 0x19930522:
                n, unwind, tries, blocks = self.words(lo+4*i+4,4)
                for j in range(n): record(self.words(unwind+8*j+4,1)[0],'unwind')
                for j in range(tries):
                    catches, first = self.words(blocks+20*j+12,2)
                    for k in range(catches): record(self.words(first+16*k+12,1)[0],'catch')
        for site in re.findall(r'^\{('+H+'),'+H+','+H+',FrameAction::open,',program,re.M):
            pc=asnum(site); lo,size,offset=self.sections['.text']
            require(lo+5<=pc<lo+size and self.raw[offset+pc-5-lo]==0x68, 'scope push')
            first=self.words(pc-4,1)[0]+16; j=0
            while True:
                level,filt,body=self.words(first+12*j,3)
                if not ((level==0xfffffffe or level<j) and TEXT[0]<=body<TEXT[1] and (not filt or TEXT[0]<=filt<TEXT[1])): break
                record(filt,'scope'); record(body,'scope'); j+=1
            require(j,'empty scope table')
        return out


def intervals(spans):
    starts = sorted(spans)
    require(all(a < spans[a] <= b for a,b in zip(starts, starts[1:])) and (not starts or starts[-1] < spans[starts[-1]]), 'invalid/overlapping spans')
    def lookup(pc):
        i=bisect_right(starts,pc)-1
        return starts[i] if i>=0 and pc < spans[starts[i]] else 0
    return lookup


def roots(path, expected, reg):
    raw=path.read_bytes()
    require(digest(raw)==expected and raw.endswith(b'\n'), 'proposal digest or missing final newline')
    rd=tab(raw); require(rd.fieldnames==MANIFEST,'proposal header')
    out={}; end=0
    for r in rd:
        a,owner,push,call,limit=[canon(r[k]) for k in MANIFEST[:-1]]
        require(None not in r and end<=a<limit and a in reg and (owner,push,call)==reg[a] and re.fullmatch('[A-Za-z_][A-Za-z0-9_]*',r['reason']), 'proposal order, witness or reason')
        out[a]=limit; end=limit
    return out


def points_to(pe, spans, reg):
    result=defaultdict(list); witnessed=set(); lookup=intervals(spans)
    if not spans: return result
    halves={h.to_bytes(2,'little') for a,b in spans.items() for h in range(a>>16,((b-1)>>16)+1)}
    pattern=re.compile(rb'(?=(..(?:'+b'|'.join(re.escape(h) for h in sorted(halves))+rb')))',re.S)
    for name,(lo,size,pos) in pe.sections.items():
        for m in pattern.finditer(pe.raw,pos,pos+size):
            target=int.from_bytes(m[1],'little'); a=lookup(target)
            if not a: continue
            at=lo+m.start()-pos
            if name=='.text' and reg[a][1]+1==at and target==a:
                require(pe.raw[m.start()-1]==0x68,'registration literal not PUSH imm32'); witnessed.add(a)
            else: result[a].append([name,hex(at),hex(target)])
    require(witnessed==spans.keys(),'missing registration address witness')
    return result


def parse_blocks(program):
    marker='static constinit const Block blocks[] = {\n'; edge='};\nstatic constinit const std::array<CallEdge,'
    require(program.count(marker)==program.count(edge)==1,'program table delimiters')
    text,tail=program.split(marker)[1].split(edge)
    out=[]; end=0
    for line in text.splitlines():
        m=BLOCK.fullmatch(line); require(m is not None,'malformed block row')
        a,b,owner=map(asnum,m.groups()[:3]); tag=m[4]
        require(end<=a<b and a==asnum(m[5]) and tag==('orphan' if not owner else 'fn' if a==owner else 'part'),'dispatch block symbol, order or bounds')
        out.append((a,b,owner)); end=b
    return out,tail


def site_rows(path):
    with path.open(encoding='ascii',newline='') as f:
        require(f.readline().rstrip('\r\n')==SITES, 'site header')
        for line in f:
            row=line.rstrip('\r\n').split('\t'); require(len(row)==8,'site width')
            yield row


def parse_sites(g,reg,func,svc,policy,handlers):
    # Only the bounded suffix containing the registered arguments needs its row text retained.
    local={}; inbound=[]; rev=defaultdict(dict); services={}; handler_edges={}; roles={}; checkpoints={}; witnesses={}; imports={}; gated=set()
    minpc=min(reg); watch={v for triple in reg.values() for v in triple}; names=Counter(); last=TEXT[0]
    for v,n,ops,o,m,k,t,why in site_rows(g/'sites.tsv'):
        pc=int(v,16); own=asnum(o); target=asnum(t); size=int(n); names[k]+=1
        require(last<=pc<pc+size<=TEXT[1],'site order'); last=pc+size
        if minpc<=pc:local[pc]=(size,own,m,k,target,why)
        if pc in watch: witnesses[pc]=(own,m,target)
        if target>=minpc:inbound.append((pc,own,target,m,k))
        if k=='stop' and why.startswith('import:'): imports[pc]=why[7:]
        if pc in policy:
            require(k=='stop','checkpoint is not stopped'); checkpoints.setdefault(own,[hex(pc),why]); gated.add(target)
        if k=='service':
            require(pc in svc,'service missing binding'); services.setdefault(own,[hex(pc),*svc[pc]])
        if k in ROLES and k!='service':roles.setdefault(own,[hex(pc),k])
        if own and k in ('branch','call') and target and target!=own:
            if target in handlers: handler_edges.setdefault(own,[hex(pc),hex(target),sorted(handlers[target])])
            if target in func:rev[target].setdefault(own,(pc,target))
    require(names['service']==len(svc), 'unused service binding')
    for a,(owner,push,call) in reg.items():
        require(witnesses[owner][0]==owner and witnesses[push][:2]==(owner,'PUSH') and witnesses[call]==(owner,'CALL',0x694c8c) and a in local and not local[a][1], 'registration witness and argument owner')
    def nearest(seeds):
        routes={owner:[end] for owner,end in seeds.items() if owner}; todo=deque(sorted(routes))
        while todo:
            v=todo.popleft()
            for w,(pc,t) in rev.get(v,{}).items():
                if w not in routes:
                    routes[w]=[[hex(pc),hex(t)],*routes[v]]; todo.append(w)
        return routes
    protected={t:[hex(t),'target of a denied W14 site'] for t in gated if t in func}
    registration={0x694c8c:['0x694c8c','W12 registration callee']}
    reach={k:nearest(s) for k,s in [('service',services),('handler',handler_edges),('checkpoint',checkpoints),('checkpoint-callee',protected),('registration',registration),('special',roles)]}
    return local,inbound,imports,reach,gated-{0},dict(names)


def inspect(g,reg,spans,func,policy,pe,program):
    handlers=pe.handlers(program); svc={canon(r['va']):(r['service'],r['import']) for r in tab((g/'services.tsv').read_bytes())}; service_names={v[1] for v in svc.values()}
    local,inbound,imports,reach,gated,kinds=parse_sites(g,reg,func,svc,policy,handlers)
    census=spans is None
    if census:
        spans={}
        for a in reg:
            pc=a
            while pc in local and (pc==a or pc not in reg) and not local[pc][1]:
                size,_,m,*_=local[pc]; pc+=size
                if m in ('JMP','RET'): break
            spans[a]=pc
    lookup=intervals(spans); literals=points_to(pe,spans,reg); refs=defaultdict(list)
    for pc,owner,t,m,k in inbound:
        a=lookup(t)
        if a and lookup(pc)!=a: refs[a].append([hex(pc),hex(owner),m,k,hex(t)])
    handlers_by=defaultdict(list)
    for pc,roles in handlers.items():
        if a:=lookup(pc):handlers_by[a].append([hex(pc),sorted(roles)])
    records={}
    for a,z in spans.items():
        protected=[[hex(pc),policy.get(pc,'checkpoint callee')] for pc in sorted(policy.keys()|gated) if a<=pc<z]; rows=[]; exits=[]; sensitive=[]; matched_imports=[]; pc=a
        while pc<z:
            require(pc in local,'nonlisting byte in span'); size,own,m,k,t,why=local[pc]; require(not own and pc+size<=z,'overlap with owner or partial instruction')
            if k in ROLES: sensitive.append([hex(pc),k])
            if m in ('JMP','CALL') and not (a<=t<z):
                name=why[7:] if why.startswith('import:') else imports.get(t) if why=='call-thunk' else None
                if name in service_names:matched_imports.append([hex(pc),name])
                exits.append(dict(site=hex(pc),form=m,kind=k,reason=why,target=hex(t) if t else '',existing_non_thunk=t in func and func[t][1]=='0',handler=sorted(handlers.get(t,())),gated=t in gated or t in policy,routes={role:routes[t] for role,routes in reach.items() if t in routes}))
            rows.append((m,k)); pc+=size
        shape='move-ret' if rows==[('MOV','native'),('RET','ret')] else 'move-direct-tail' if rows==[('MOV','native'),('JMP','stop')] and exits and exits[-1]['reason']=='out-of-body-branch' and exits[-1]['existing_non_thunk'] else 'other'
        records[hex(a)]=dict(end=hex(z),shape=shape,rows=len(rows),extra_address_literals=literals[a],external_direct_targets=refs[a],handler_bytes=handlers_by[a],policy_bytes=protected,owned_sensitive_if_accepted=sensitive,stopped_import_with_W14_binding_elsewhere=matched_imports,external_transfers=exits)
    return records,{'handler_addresses':len(handlers),'handler_roles':dict(Counter(role for roles in handlers.values() for role in roles)), 'checkpoint_sites':len(policy),'checkpoint_callees':len(gated),'kinds':kinds}


def hazards(record):
    reasons=[k for k in ('extra_address_literals','external_direct_targets','handler_bytes','policy_bytes','owned_sensitive_if_accepted','stopped_import_with_W14_binding_elsewhere') if record[k]]
    if record['shape']=='other':reasons.append('not-simple-closed-shape')
    for e in record['external_transfers']:
        if e['handler'] or e['gated']:reasons.append('protected-destination')
        reasons.extend('existing-owner-route:'+k for k in e['routes'])
    return sorted(set(reasons))


def candidate(g,cand,records,proposed,owners,receipt,root_sha,oldfunc):
    # Run ExitDelta first; its old/new map arithmetic and raw listing proofs are not replaced here.
    newraw=owners.read_bytes(); new=members(newraw); fresh=new.keys()-oldfunc.keys()
    require(set(oldfunc)<=set(new) and all(new[a]==meta for a,meta in oldfunc.items()),'old owner changed')
    require(members((cand/'functions.tsv').read_bytes())==new,'candidate generated functions vs new export')
    require(fresh<=proposed.keys(),'fresh owner absent from proposal')
    for a in fresh:
        r=new[a]; require(r[1]=='0' and r[4].split(';')==[f'{a:08x}-{proposed[a]-1:08x}'] and int(r[3])==proposed[a]-a,'fresh owner thunk, range or byte count')
    r=json.loads(receipt.read_bytes()); pins={'old':OWNER_SHA,'registrations':REG_SHA,'new':digest(newraw),'sites':PIN['sites.tsv'],'proposed':root_sha}
    require(r['status']=='PASS_OWNER_METADATA_ONLY' and r.get('authorization')=='none' and r['sha256']==pins,'incompatible ExitDelta receipt')
    require(r.get('added_entries')==[hex(a) for a in sorted(fresh)] and r.get('skipped_entries')==[hex(a) for a in sorted(proposed.keys()-fresh)],'accepted/skipped roots disagree with receipt')
    for name in set(PIN)-{'sites.tsv','functions.tsv','program.cpp'}:
        require(filehash(cand/name)==PIN[name], 'changed invariant: '+name)
    before=(g/'program.cpp').read_text('ascii'); after=(cand/'program.cpp').read_text('ascii'); blocks,edges=parse_blocks(after)
    require(edges==parse_blocks(before)[1],'call edges, frames or program entry changed')
    changes={a:hazards(records[hex(a)]) for a in sorted(fresh)}; spans={a:proposed[a] for a in fresh}; claimed=intervals(spans)
    cursor=0; end=0; delta=hashlib.sha256(b'va\tsize\towner\n'); count=0; tails=0
    for old,row in zip_longest(site_rows(g/'sites.tsv'),site_rows(cand/'sites.tsv')):
        require(old and row,'site row count'); pc=asnum(old[0]); own=claimed(pc); size=int(old[1]); row_owner=asnum(row[3]);
        # Dispatch block ranges tile precisely the instruction bytes, not gaps/padding.
        if not end:
            require(cursor<len(blocks) and pc==blocks[cursor][0],'block not tiled from first byte'); end=pc
        lo,hi,block_owner=blocks[cursor]
        require(end==pc and pc+size<=hi and block_owner==row_owner,'block hole, overlap or owner'); end=pc+size
        if end==hi:cursor+=1; end=0
        if not own:
            require(old==row,f'{pc:#x}: non-owner delta outside accepted span'); continue
        require(not old[3] and row[3]==hex(own) and old[:3]==row[:3] and old[4]==row[4] and old[6]==row[6],f'{pc:#x}: wrong newly owned row')
        tail=(records[hex(own)]['shape']=='move-direct-tail' and pc+size==spans[own])
        if tail:
            require(row[5]=='branch' and not row[7], f'{pc:#x}: expected same direct target as an owned tail branch'); tails+=1
        else:
            require(old[5:]==row[5:], f'{pc:#x}: non-tail authority change')
        delta.update(f'{pc:#x}\t{size}\t{own:#x}\n'.encode('ascii')); count+=1
    require(cursor==len(blocks) and end==0,'unconsumed candidate dispatch block')
    require(r.get('expected_owner_delta_sha256')==delta.hexdigest() and r.get('added_sites')==count,'generated owner-delta digest or count')
    return dict(accepted=len(fresh),newly_owned_rows=count,new_tail_branches=tails,owner_delta_sha256=delta.hexdigest(),findings={hex(a):v for a,v in changes.items() if v})


def run():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument('--roots',type=Path);p.add_argument('--proposal-sha256');p.add_argument('--candidate',type=Path);p.add_argument('--owners',type=Path);p.add_argument('--owner-receipt',type=Path); args=p.parse_args()
    require(bool(args.roots)==bool(args.proposal_sha256),'--roots and --proposal-sha256 form a pair')
    require((not any((args.candidate,args.owners,args.owner_receipt))) or all((args.candidate,args.owners,args.owner_receipt,args.roots)), 'candidate mode requires proposal, generated dir, new export and ExitDelta receipt')
    g=W16/'generated'
    for n,h in PIN.items():require(filehash(g/n)==h,'W16 baseline digest: '+n)
    raw=W13.read_bytes(); require(digest(raw)==OWNER_SHA,'W13 approved map digest'); funcs=members(raw)
    require(funcs==members((g/'functions.tsv').read_bytes()),'W14 owner join')
    raw=W12.read_bytes(); require(digest(raw)==REG_SHA,'W12 registration digest'); reg={canon(r['argument']):tuple(canon(r[k]) for k in ('root','push','registration_call')) for r in tab(raw) if r['argument_last_class']=='orphan-entry'}
    require(len(reg)==127,'registration cohort'); raw=IMAGE.read_bytes();require(digest(raw)==IMAGE_SHA,'PE digest'); pe=PE(raw)
    raw=(W16/'source/tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n',b'\n'); require(digest(raw)==POLICY_SHA,'policy digest'); policy={asnum(r['primary_va']):r['id'] for r in tab(raw) if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    proposed=roots(args.roots,args.proposal_sha256,reg) if args.roots else None
    records,summary=inspect(g,reg,proposed,funcs,policy,pe,(g/'program.cpp').read_text('ascii')); flagged={a:h for a,r in records.items() if (h:=hazards(r))}
    out={'approval':False,'mode':'proposal' if args.roots else 'census-first-linear-terminal-not-extent','proposal_sha256':args.proposal_sha256,'w16_sites_sha256':PIN['sites.tsv'],'summary':summary,'shapes':dict(Counter(r['shape'] for r in records.values())),'conservative_findings':flagged,'records':records}
    if args.candidate:
        outcome=candidate(g,args.candidate,records,proposed,args.owners,args.owner_receipt,args.proposal_sha256,funcs);out['candidate']=outcome
    print(json.dumps(out,indent=1,sort_keys=True)); return int(bool(out['candidate']['findings']) if args.candidate else bool(args.roots and flagged))

if __name__=='__main__':
    try: sys.exit(run())
    except (ValueError, OSError, KeyError, IndexError, struct.error, TypeError) as e:
        print(json.dumps({'status':'refused','error':str(e),'approval':False}));sys.exit(2)
