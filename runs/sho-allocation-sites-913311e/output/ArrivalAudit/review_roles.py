"""Independent projections for comparing AllocationRefs' role exclusions. No grants or traversal.

Uses the opposite join direction: from canonical old candidate owners and current PE / W22
closed ranges to actual policy records, catch/unwind table cells, CRT slots and registration
sites. Sharing a parent is not the same thing as overlapping a protected instruction.
"""
import argparse
from bisect import bisect_right
from collections import Counter,defaultdict,deque
import io
import json
from pathlib import Path
import re
import runpy
import struct
import sys

HERE=Path(__file__).resolve().parent
A=runpy.run_path(str(HERE/'arrivals.py'))  # this worker's static reader only
pin,need,hx,tab,sha,Image=(A[k] for k in ('pin','need','hx','tab','sha','Image'))
PINS=A['PINS']; W23=A['W23']; INPUTS={'constructors':'checks/constructors.tsv','sites':'generated/sites.tsv','bindings':'checks/register-proof.json','program':'generated/program.cpp','metadata':'generated/generated.json'}

W22_OUTPUT='runs/sho-script-owners-913311e/output/'
DOCUMENTED={
    'PropertyRoots/anchors.tsv':'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab',
    'PropertyRoots/refusals.tsv':'d02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
    'ProtocolRoots/anchors.tsv':'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9',
    'ProtocolRoots/refusals.tsv':'261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b',
}

def cpp_graph(root,gen,program,owner,groups,wins,im,peer=None):
    # Independent input for this comparison: actual emitted C++ labels and transfer
    # literals, not the peer's sites.tsv projection, handoff paths or verdicts.
    lo=im.code.va; hi=lo+im.code.virtual; steps=bytearray(hi-lo); jumps={}; starts=set(); crossed=set(); kinds=Counter()
    for m in re.finditer(rb'^\{(0x[0-9a-f]+),0x[0-9a-f]+,0x[0-9a-f]+,&(?:fn|part|orphan)_[0-9a-f]{8}\},$',program,re.M): starts.add(hx(m[1]))
    for p,w in wins.items():
        if any(v in starts for v in range(w.push+1,w.end)): crossed.add(p)
    for name,pinval in gen['files'].items():
        if not re.fullmatch(r'bands/[0-9a-f]{8}\.cpp',name):continue
        data=pin(root/W23/'generated'/name,pinval)
        for c in A['CASE'].finditer(data):
            pc=hx(c[1]); n=int(c[3]); z=pc+n; role=c[4]; own=owner(pc); kinds[role]+=1
            if not own:continue
            s=c.end(); e=data.index(b'\n',s); nxt=False
            if role in A['NEXT_KINDS']:nxt=True
            elif role==b'branch':
                m=A['BRANCH'].match(data,s,e); need(m and hx(m[3])==z,'bad emitted branch'); jumps[pc]=hx(m[2]); nxt=data.find(b'op_JMP_',s,e)<0
            elif role in (b'call',b'initializer'):
                m=A['CALL'].fullmatch(data,s,e);need(m and hx(m[3])==pc and hx(m[5])==z,'bad emitted call');jumps[pc]=hx(m[4]);nxt=True
            elif role not in (b'stop',b'ret'):raise ValueError('unknown emitted role')
            # The synthetic dispatcher does not change the owner for a plain continuation.
            if nxt and owner(z)==own:steps[pc-lo]=n
    need(sum(kinds.values())==1422697,'incomplete generated graph')
    def project(seeds,extra):
        mark=set(seeds); queue=deque(seeds)
        while queue:
            v=queue.popleft()
            if not lo<=v<hi: continue
            n=5 if v in extra else steps[v-lo]; t=jumps.get(v)
            if n and v+n not in mark:mark.add(v+n);queue.append(v+n)
            if t is not None and t not in mark:mark.add(t);queue.append(t)
        return {'nodes':len(mark),'candidate_sites':[hex(v) for v in sorted(mark & wins.keys())]}
    result={name:{'seeds':len(seeds),'stopped':project(seeds,()),'conditional':project(seeds,wins)} for name,seeds in groups.items()}; checked={}
    if peer:
        receipt,paths=peer; expected_keys=set(); paths_n=arcs=0
        for name,seeds in groups.items():
            pgroup=receipt['exposures'][name]; group=result[name]; need(len(seeds)==pgroup['addresses'],'peer seed count '+name)
            for mode in ('stopped','conditional'):
                key=name+'-'+mode; our=group[mode]; theirs=pgroup[mode]; pp=paths.get(key,{}); hits=set(our['candidate_sites']); extra=wins if mode=='conditional' else ()
                need(set(pp)==hits and our['nodes']==theirs['nodes'] and len(hits)==theirs['windows'],'peer projection mismatch '+key)
                if hits:expected_keys.add(key)
                for destination,route in pp.items():
                    vs=[hx(x) for x in route];need(vs and vs[0] in seeds and vs[-1]==hx(destination) and len(set(vs))==len(vs),'invalid peer route endpoints '+key)
                    for a,b in zip(vs,vs[1:]):
                        n=(5 if a in extra else steps[a-lo]) if lo<=a<hi else 0
                        need((n and a+n==b) or jumps.get(a)==b,'peer path lacks an emitted adjacency '+key+': '+hex(a)+' -> '+hex(b));arcs+=1
                    paths_n+=1
        need(set(paths)==expected_keys,'unrecognized supplemental peer route keys');checked={'profiles':2*len(groups),'nonempty_profile_groups':len(expected_keys),'ordered_routes':paths_n,'adjacent_pairs':arcs}
    return result,crossed,checked

def analyze(root,peer=None):
    inp={k:pin(root/k,PINS[k]) for k in (A['GUARD'],A['WITNESS'],A['PRIOR'])}; wins,_=A['inventory'](inp); del inp
    index=json.loads(pin(root/(W23+'INDEX.json'),PINS[W23+'INDEX.json']))['integrity']; gen=json.loads(pin(root/(W23+INPUTS['metadata']),index[INPUTS['metadata']]))
    index['generated/program.cpp']=gen['files']['program.cpp']; index['checks/constructors.tsv']='feee34e698471ac98f2245678c38608aa89af24c9999eb68bf84d7cdc9896500'
    d={k:pin(root/(W23+name),index[name]) for k,name in INPUTS.items() if k!='metadata'}; ctor_receipt=json.loads(pin(root/(W23+'checks/constructors.json'),index['checks/constructors.json']))
    need(ctor_receipt['authorized'] is False and ctor_receipt['sites_sha256']==A['SEALED'] and ctor_receipt['dispatch_gate']['site']=='0x694da1','constructor receipt authority')
    func=pin(root/A['OWNER'],PINS[A['OWNER']]); im=Image(pin(root/A['IMAGE'],PINS[A['IMAGE']]))
    policy=pin(root/'tools/offline/checkpoints.tsv',gen['inputs']['policy']); spath='runs/sho-script-owners-913311e/proposed.tsv'; scripts=pin(root/spath,gen['inputs']['compiler'][spath])
    names={}; spans=[]
    for r in tab(func):
        own=hx(r['entry_va']); names[own]=r['name']
        for rg in r['inclusive_ranges'].split(';'):
            x,y=map(hx,rg.split('-')); spans.append((x,y+1,own))
    spans.sort(); starts=[v[0] for v in spans]
    def owner(va):
        j=bisect_right(starts,va)-1; return spans[j][2] if j>=0 and va<spans[j][1] else 0
    args={w.owner for w in wins.values()}; need(all(owner(w.push)==w.owner==owner(w.end-1) for w in wins.values()),'window coverage')
    # A row is a candidate role only when an actual table cell identifies that owner.
    # All half-open interval intersections below are bytewise, not +/- radius tests.
    byowner=defaultdict(lambda:defaultdict(list)); strict=set(); hit_owners=set(); cpolicy=Counter(); seen_policy=set()
    for r in tab(policy):
        if r['image']!='sho': continue
        state=r['if_presented']; cpolicy[state]+=1
        for role,field in (('primary','primary_va'),('evidence','additional_evidence_vas')):
            for x in r[field].split():
                if x=='-': continue
                va=hx(x); o=owner(va); seen_policy.add(va)
                if o in args:
                    byowner[o]['checkpoint.'+role+'.'+state].append([hex(va),r['id']]);hit_owners.add(o)
                    if state in ('gated','unsupported'):strict.add(o)
    # Read-only metadata census of catch/unwind callback values, not handler execution.
    def words(va,n): return struct.unpack_from('<'+str(n)+'I',im.data,im.offset(va,4*n))
    def rec(table,role,pc,cell,funcinfo):
        if pc in args: byowner[pc][role].append({'entry':hex(pc),'metadata_va':hex(cell),'funcinfo':hex(funcinfo),'table':hex(table),'W22_name':names[pc]});strict.add(pc)
    rd=next(s for s in im.sections if s.name=='.rdata'); eh=Counter(); role_targets=defaultdict(set)
    for i,magic in enumerate(words(rd.va,min(rd.virtual,rd.length)//4)):
        if magic not in (0x19930520,0x19930521,0x19930522): continue
        fi=rd.va+4*i; count,uw,ntry,tr=words(fi+4,4); eh['funcinfo']+=1
        for j in range(count):
            cell=uw+8*j+4; pc=words(cell,1)[0]
            if pc: eh['unwind_cells']+=1;role_targets['unwind'].add(pc);rec(uw,'unwind.owner',pc,cell,fi)
        for j in range(ntry):
            n,table=words(tr+20*j+12,2)
            for k in range(n):
                cell=table+16*k+12;pc=words(cell,1)[0];eh['catch_cells']+=1;role_targets['catch'].add(pc);rec(table,'catch.owner',pc,cell,fi)
    # Distinguish an existing sealed register owner from the actual protected load-to-invoke range.
    reg=json.loads(d['bindings'])['bindings']; protected_ranges=[(hx(r['load']),hx(r['pc'])+2,hx(r['owner'])) for r in reg if r['kind']=='invoke']; overlap=defaultdict(list)
    for r in reg:
        o=hx(r['owner']); p=hx(r['pc']);
        if o in args: byowner[o]['seal.parent'].append([hex(p),r['kind'],r['symbol']])
    for pc,w in wins.items():
        for lo,hi,o in protected_ranges:
            if w.push<hi and lo<w.end: overlap[pc].append(['seal-span',hex(lo),hex(hi),hex(o)])
    groups={}; script_doc=set(); property_witness=defaultdict(set)
    for name,hashval in DOCUMENTED.items():
        for r in tab(pin(root/(W22_OUTPUT+name),hashval)):
            en,cell=hx(r['entry']),hx(r['witness']); script_doc.add(en)
            if name.startswith('Protocol'):need(words(cell,1)==(en,),'protocol cell != documented target')
            else:property_witness[cell].add(en)
    groups['script-documented']=script_doc; groups['script-accepted']={hx(r['entry']) for r in tab(scripts)}
    # C++ slots are never invocation authority, even if the sole first-site witness is an allocation.
    first=defaultdict(list); roots=set(); slots={}; ct=0
    for r in tab(d['constructors']):
        slot,o=hx(r['slot_va']),hx(r['root']); need(words(slot,1)==(o,) and slot not in slots,'constructor slot identity'); slots[slot]=o; roots.add(o);ct+=1
        if o in args: byowner[o]['constructor.root'].append(hex(slot))
        x=r['first_site'];
        if x and hx(x) in wins: first[hx(x)].append([hex(slot),hex(o),r['class']])
    need(ct==len(roots)==ctor_receipt['roots'] and all(len(first.get(hx(x['site']),()))==x['roots'] for x in ctor_receipt['shared_first_sites'] if hx(x['site']) in wins),'constructor census and shared-first-site disagreement')
    # W22 repaired roles are metadata-only. Match both target namespace and witness ownership.
    for r in tab(scripts):
        x,z,o=map(hx,(r['entry'],r['end_exclusive'],r['owner']))
        if x in args: byowner[x]['W22.script-target'].append([hex(z),r['role'],r['witness']])
        if o in args: byowner[o]['W22.script-source-parent'].append([hex(x),r['role'],r['witness']])
    # Bind lexical registration literals across only contiguous same-owner MOV/MOVSS rows;
    # not proof of a completed registration, live argument value, or a returning callback.
    s=io.BytesIO(d.pop('sites')); need(s.readline()==A['SITES_HEADER'],'sites header'); previous_end=0; previous_owner=0; pushed=None; regcounts=Counter(); exit_values=set(); live_role_kinds=Counter(); policy_sites={}; denied_targets=set(); regrows=[]; denied_pcs={hx(r['primary_va']) for r in tab(policy) if r['image']=='sho' and r['if_presented'] in ('gated','unsupported')}
    for line in s:
        q,n,_,o,m,kind,t,why=line.rstrip(b'\r\n').split(b'\t'); v=hx(q); size=int(n); own=hx(o) if o else 0
        if v in seen_policy: policy_sites[hex(v)]=[hex(own),m.decode(),kind.decode(),t.decode(),why.decode()]
        if v in denied_pcs:
            need(kind==b'stop' and why.startswith(b'offline:'),'policy seed not a stopped checkpoint')
            if t:denied_targets.add(hx(t))
        if v in property_witness:
            b=im.text(v,size)
            for target in property_witness.pop(v):need(struct.pack('<I',target) in b,'property target absent from W23 exact source row '+hex(v))
        if previous_end!=v or previous_owner!=own:pushed=None
        if kind in (b'bind',b'invoke',b'initializer',b'service',b'data'): live_role_kinds[kind.decode()]+=1
        if t==b'0x694c8c' and m==b'CALL':
            need(im.text(v,5)==b'\xe8'+struct.pack('<i',0x694c8c-v-5),'non-E8 registration'); regcounts['direct-E8']+=1
            if own in args: byowner[own]['registration.parent'].append(hex(v))
            need(pushed is not None,'no contiguous lexical registration literal'); push,e,gap=pushed;exit_values.add(e); regcounts['MOV_gap_'+str(gap)]+=1; regrows.append([hex(v),hex(push),hex(own),hex(e)])
            if e in args:byowner[e]['registration.pushed-exit'].append([hex(own),hex(push),hex(v)])
        if m==b'PUSH' and size==5 and kind==b'native' and im.text(v,1)==b'\x68':pushed=(v,struct.unpack('<I',im.text(v+1,4))[0],0)
        elif pushed is not None and kind==b'native' and m in (b'MOV',b'MOVSS'):pushed=(pushed[0],pushed[1],pushed[2]+1)
        else:pushed=None
        previous_end,previous_owner=v+size,own
    need(not property_witness,'unlisted property witness')
    frames=[]; text=d['program']; ef=re.compile(rb'^\{(0x[\da-f]+),(0x[\da-f]+),(0x[\da-f]+),FrameAction::(open|close),\d+,(0x[\da-f]+),(0x[\da-f]+)\},$',re.M)
    for m in ef.finditer(text):
        pc,to,r=hx(m[1]),hx(m[2]),hx(m[3]); own=owner(pc); frames.append([hex(pc),hex(to),hex(r),m[4].decode()])
        if own in args:byowner[own]['frame.parent'].append([hex(pc),hex(to),m[4].decode()])
        if to in args:byowner[to]['frame.helper'].append([hex(pc),m[4].decode()])
    # Complete PE-derived exceptional entry set for negative-only graph comparisons.
    # FS install words match the loader table in this PE; the nine scope tables add 16.
    off=im.offset(im.base+struct.unpack_from('<I',im.data,im.optional+96+80)[0],72); safe,n=struct.unpack_from('<II',im.data,off+64)
    exceptional=set.union(set(),*role_targets.values())|{im.base+r for r in words(safe,n)}; scopes=set()
    for m in re.finditer(rb'\x68(.{4})\x64\xa1\x00\x00\x00\x00',im.data[im.code.raw:im.code.raw+im.code.virtual],re.S):
        o=im.code.raw+m.start(); h=struct.unpack('<I',m[1])[0]; need(h in exceptional,'unlisted handler literal')
        if im.data[o-7:o-4]==b'\x6a\xfe\x68':scopes.add(struct.unpack_from('<I',im.data,o-4)[0])
    for v,t,z,mode in frames:
        if mode=='open':pc=hx(v);need(im.text(pc-5,1)==b'\x68','scope table literal');scopes.add(words(pc-4,1)[0])
    for x in scopes:
        ix=0
        while True:
            level,filt,body=words(x+16+12*ix,3)
            if level!=0xfffffffe and level>=ix:break
            if not im.code.va<=body<im.code.va+im.code.virtual or (filt and not im.code.va<=filt<im.code.va+im.code.virtual):break
            exceptional.add(body)
            if filt:exceptional.add(filt)
            ix+=1
        need(ix,'empty scoped table')
    bind_path='checks/service-bindings.json';sb=json.loads(pin(root/(W23+bind_path),index[bind_path]));need(sb['ok'] and sb['cpp_stopped']=='0x694da1','binding evidence drift')
    groups.update({'handler':exceptional,'denied-target':denied_targets,'initializer-root':roots,'exit-root':exit_values,'c-callback':{hx(t) for t in sb['callbacks']},'frame-target':{hx(t) for _,t,_,_ in frames},'entry':{im.base+struct.unpack_from('<I',im.data,im.optional+16)[0]},'window-callback':{0x4012b0},'registration-helper':{0x694c8c,0x694bed}})
    graph,crossed,path_check=cpp_graph(root,gen,d['program'],owner,groups,wins,im,peer)
    designated={p for p,w in wins.items() if w.owner in strict}|set(overlap)
    direct_role_seeds=set.union(set(),*(s for name,s in groups.items() if name not in ('initializer-root','entry'))); protected_owners={owner(v) for v in direct_role_seeds}|{hx(r['owner']) for r in reg}
    all_negative=designated|crossed|{p for p,w in wins.items() if w.owner in protected_owners}
    for name,x in graph.items():
        if name!='initializer-root':all_negative.update(hx(p) for p in x['conditional']['candidate_sites'])
    named={hex(p):{'owner':hex(w.owner),'name':names[w.owner],'roles':dict(byowner[w.owner])} for p,w in sorted(wins.items()) if w.owner in byowner}
    if path_check:graph['peer_paths_verified']=path_check
    return wins,all_negative,{'role':'independent AllocationRefs cross-check; role proximity is not new authority','W23_emitted_graph':graph,'partition_holds':[hex(p) for p in sorted(crossed)],'computed_union':[hex(p) for p in sorted(all_negative)], 'strict_handler_or_gated_parent_or_seal_overlap':[hex(x) for x in sorted(designated)],'role_by_candidate':named,'seal_range_hits':{hex(p):rows for p,rows in sorted(overlap.items())},'CXX_first_sites':{hex(p):rows for p,rows in sorted(first.items())},'cxx_slots':ct,'cxx_distinct_roots':len(roots),'frame_edges':frames,'exit_registration_counts':dict(regcounts),'distinct_pushed_exits':len(exit_values),'registration_fields_call_push_owner_target':regrows,'current_policy_counts':dict(cpolicy),'current_policy_site_roles':policy_sites,'exception_cells':dict(eh),'distinct_exception_targets':{k:len(v) for k,v in role_targets.items()},'service_roles':dict(live_role_kinds),'pins':{**{W23+n:index[n] for n in [*INPUTS.values(),bind_path,'checks/constructors.json']},**{W22_OUTPUT+n:h for n,h in DOCUMENTED.items()},spath:gen['inputs']['compiler'][spath],A['OWNER']:PINS[A['OWNER']],A['IMAGE']:PINS[A['IMAGE']],'tools/offline/checkpoints.tsv':gen['inputs']['policy']}}

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--repo',type=Path,default=A['REPO']);p.add_argument('--peer-holds',type=Path);p.add_argument('--peer-sha');p.add_argument('--peer-receipt',type=Path);p.add_argument('--peer-receipt-sha');p.add_argument('--approved',type=Path);p.add_argument('--approved-sha');p.add_argument('--emit',action='store_true');args=p.parse_args();peer=None
    if args.peer_receipt:
        need(args.peer_receipt_sha and args.peer_holds and args.peer_sha,'peer receipt must be explicitly pinned and paired with negative TSV');receipt=json.loads(pin(args.peer_receipt,args.peer_receipt_sha))
        need(receipt['baseline']==A['SEALED'] and receipt['negative_only_sha']==args.peer_sha and receipt['authorization']=='none','negative-only peer receipt identity');peer=(receipt,json.loads(pin(args.peer_receipt.with_name('references.json'),receipt['references_sha']))['paths'])
    wins,required,report=analyze(args.repo,peer)
    if peer:report.update(peer_receipt_sha256=args.peer_receipt_sha,peer_paths_sha256=peer[0]['references_sha'])
    if args.peer_holds:
        need(args.peer_sha,'peer review requires --peer-sha');data=pin(args.peer_holds,args.peer_sha);count=A['approved'](data,wins,{});actual={hx(r['pc']) for r in tab(data)}
        report.update(peer_rows=count,peer_sha256=sha(data),missing_role_holds=[hex(x) for x in sorted(required-actual)],additional_peer_holds=[hex(x) for x in sorted(actual-required)])
    need(not report.get('missing_role_holds') and not report.get('additional_peer_holds'),'peer union differs; discrepancy requires reconciliation')
    if args.approved_sha:need(args.approved is not None,'--approved-sha requires --approved')
    if args.approved:
        b=pin(args.approved,args.approved_sha) if args.approved_sha else args.approved.read_bytes(); checked=A['approved'](b,wins,{v:[['W23 role or partition veto']] for v in required});report.update(approved_rows=checked,approved_sha256=sha(b))
    if args.emit:(HERE/'peer-evidence.json').write_bytes((json.dumps(report,separators=(',',':'),sort_keys=True)+'\n').encode('ascii'))
    print(json.dumps({k:v for k,v in report.items() if k not in ('role_by_candidate','CXX_first_sites','registration_fields_call_push_owner_target','current_policy_site_roles','frame_edges','pins')},sort_keys=True))

if __name__=='__main__':
    try:main()
    except (ValueError,KeyError,OSError,struct.error) as e:sys.exit('REFUSED: '+str(e))
