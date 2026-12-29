"""W45 structural effect scope. Preflight projects only the supplied signed subset."""
from collections import Counter, defaultdict
import hashlib
import io
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from common import Evidence, arguments, hx, jsonout, need, sha, tsv, vec
from graph import Graph
from roles import discover
from access import audit
from optional import detached
from origins import cut_roles

PROTECTED=('PE','C-callback','window-procedure','activation','native-review','constructor','handler','installer','installer-owner','handler-owner','exit','script','checkpoint','policy-stop','beyond-policy-target','initializer','switch-cuts','frame','registrar','registrar-owner','method-creator-owner','service','data','bind','invoke','source-literals','prior-non-TLS-literals','prior-owned-method','W42-packet-owner','source-label:target','source-label:witness')
WIDE=PROTECTED+('prior-literals','owner-entry','block-start')

def receipt(s):
    h=hashlib.sha256();
    for p in sorted(s):h.update(p.to_bytes(4,'little'))
    return {'count':len(s),'le32_sha':h.hexdigest()}

def bitmap(g,ids):
    raw=bytearray((len(g.pc)+7)//8)
    for i in ids:raw[i//8]|=1<<(i%8)
    return int.from_bytes(raw,'little')

def indices(bits):
    if not bits:return set()
    data=bits.to_bytes((bits.bit_length()+7)//8,'little')
    return {n*8+j for n,b in enumerate(data) if b for j in range(8) if b>>j&1}

def analysis(e,g,fs,ctab,selected,stage):
    can=g.solve();roots=g.roles;con={};rr={};hits=[];ctor=[];categories=Counter();loose=stage+'-liberal';match=stage+'-matched';terms={i for i in g.terminal if not g.linear[i]}; pc=g.pc
    for mode,stress in [(match,False),(loose,True)]:
        rev=g.reverse(fs,can,stress);reach=lambda p:tuple(fs[j] for j in range(len(fs)) if rev[g.ident(p)]>>j&1)
        all_prev=defaultdict(list)
        for i,mask in enumerate(rev):
            if mask:
                for j,p in enumerate(fs):
                    if mask>>j&1:all_prev[p].append(g.pc[i])
        rr[mode+':all-listed-starts']={hex(p):receipt(v) for p,v in all_prev.items()}
        for role,seeds in sorted(roots.items()):
            counts=Counter();origins=set();direct=set()
            for p in sorted(seeds):
                up=reach(p) if g.ident(p) else ()
                if p in fs:direct.add(p)
                if up:
                    counts.update(up);origins.add(p);hits.append((mode,role,hex(p),','.join(map(hex,up))))
            rr[mode+':'+role]=dict(seeds=len(seeds),origins=receipt(origins),per_fs={hex(k):v for k,v in counts.items()},literal_fs=hx(direct))
        for row in ctab:
            p=int(row['root'],16);i=g.ident(p);up=reach(p);ctor.append((mode,row['slot_index'],row['slot_va'],row['root'],row['class'],row['first_site'],int(can[i]),vec(up)))
            if up:categories[(mode,row['class'])]+=1
        for role in WIDE:
            con[(mode,role)]=bitmap(g,g.forward(roots[role],can,stress))
        for p in fs:
            con[(mode,hex(p))]=bitmap(g,g.forward([p],can,stress))
    tsv(e.out/(stage+'-contacts.tsv'),'mode root_role origin fs',hits);tsv(e.out/(stage+'-constructors.tsv'),'mode index cell root baseline_class baseline_first_site return_witness fs',ctor)
    return can,con,rr,dict((mode+':'+k,v) for (mode,k),v in categories.items())

def main():
    args=arguments();need(not(args.post and args.inspection),'inspection cannot be postflight');e=Evidence(args);g=Graph(e);ctab,pe=discover(e,g);ceiling,fs,classes,holds=audit(e,g);fs.sort();need(len(fs)==9,'owned held windows')
    optional=detached(e,g,fs,ctab);jsonout(e.out/'optional.json',optional)
    origins=cut_roles(e,g);jsonout(e.out/'origins.json',origins)
    co,old,old_roles,old_ctr=analysis(e,g,fs,ctab,set(),'baseline');g.open_fields(e.rows);cn,new,new_roles,new_ctr=analysis(e,g,fs,ctab,e.rows,'projected')
    tsv(e.out/'new-returns.tsv','pc owner',((hex(g.pc[i]),hex(g.owner[i])) for i in range(1,len(g.pc)) if cn[i] and not co[i]))
    tsv(e.out/'new-call-resumes.tsv','call owner target resume',((hex(g.pc[i]),hex(g.owner[i]),hex(g.pc[g.call[i][0]]),hex(g.pc[i+1])) for i,targets in g.call.items() if all(cn[t] for t in targets) and not all(co[t] for t in targets)))
    delta={};effects=[];terms=[];ridx={k:{g.ident(p) for p in ss if g.ident(p)} for k,ss in g.roles.items() if k in WIDE or k in ('timing','constructor-gate','registrar-owner','method-creator','handler-metadata')};ridx['old-terminal']=set(g.terminal)-{g.ident(p) for p in e.rows};ridx['ordinary-call']=set(g.call);ridx['return']=set(g.ret)
    for (mode,role),seen in new.items():
        before=old[(mode.replace('projected','baseline'),role)];gain=indices(seen&~before);need(not (before&~seen),'nonmonotonic scope');dr={}
        for k,ids in ridx.items():
            overlap={g.pc[i] for i in gain&ids};dr[k]=receipt(overlap)
            effects.extend((mode,role,k,hex(p)) for p in sorted(overlap))
        for i in sorted(gain&ridx['old-terminal']):terms.append((mode,role,hex(g.pc[i]),hex(g.owner[i]),g.terminal[i]))
        delta[mode+':'+role]=dict(before=before.bit_count(),after=seen.bit_count(),gain=receipt({g.pc[i] for i in gain}),loss=0,gained_roles=dr)
    tsv(e.out/'gained-roles.tsv','mode starting_class gained_role pc',effects);tsv(e.out/'gained-barriers.tsv','mode starting_class pc owner reason',terms)
    jsonout(e.out/'root-sets.json',dict(baseline=old_roles,projected=new_roles));jsonout(e.out/'deltas.json',delta)
    reasons=[]
    if origins['listed_interior_entrances'] or origins['unresolved_near_entries'] or origins['selected_raw_words']:reasons.append('unclosed raw word/direct transfer contact')
    if optional['selected_windows_in_original'] or optional['selected_owners_in_original']:reasons.append('original detached constructor contact')
    for p in sorted(e.rows):
        if holds[p]:reasons.append('unresolved typed use at '+hex(p))
    for mode in ('matched','liberal'):
        for role in PROTECTED:
            if delta['projected-'+mode+':'+role]['gain']['count'] or any(hex(p) in old_roles['baseline-'+mode+':'+role]['per_fs'] for p in e.rows):reasons.append(mode+':'+role)
        for pc,v in origins['direct_caller_lineage'].items():
            callers=g.forward([int(v['owner'],16)],cn,mode=='liberal')
            if g.ident(int(pc,16)) in callers:reasons.append('call reached from originating owner ('+mode+'): '+pc)
    if reasons and not args.inspection:raise ValueError('scope holds: '+', '.join(reasons))
    post=False
    if args.post:
        # The scope needs only these control labels; MachineDelta binds all emitted code.
        postpin=json.loads((args.post/'generated.json').read_bytes())['files'];need(all(postpin[k]==e.pins[k] for k in ('program.cpp','services.tsv','switches.tsv')),'post control catalog');
        for k in ('program.cpp','services.tsv','switches.tsv'):need(sha((args.post/k).read_bytes())==e.pins[k],'post controls')
        observed=(args.post/'sites.tsv').read_bytes();need(sha(observed)==postpin['sites.tsv'],'post sites seal')
        got=io.BytesIO(observed);oldstream=io.BytesIO(e.sites);need(next(got)==next(oldstream),'post header'); aligned=0
        for l in oldstream:
            x=next(got,None);need(x is not None,'post truncated')
            if l==x:
                p=int(l[2:l.index(b'\t')],16);need(p not in e.rows,'missing TLS selection');continue
            row=l.rstrip(b'\n').split(b'\t');p=int(row[0],16)
            if p not in e.rows:
                need(row[3:]==[b'',b'MOVAPS',b'stop',b'',b'sse-packed-memory'] and p in (0x7fa999,0x7fa99c,0x7fa9a0,0x7fa9a4,0x7faa30),'unrelated delta');aligned+=1
            else:need(row[4:]==[b'MOV',b'stop',b'',b'unknown-thread-field'],'prior TLS reason')
            need(x==b'\t'.join(row[:5]+[b'native',b'',b''])+b'\n','noncanonical post row')
        need(not got.read(1) and aligned==5,'post tail/incomplete separate aligned family');post=True
    summary=dict(scope='static labels only; no new root, callback, or host grant',active_classifications=classes,pinned_image=pe,baseline_returnable=sum(co),projected_returnable=sum(cn),new_returnable_entries=hx(p for p in g.roles['owner-entry'] if cn[g.ident(p)] and not co[g.ident(p)]),decision=hx(e.rows),wire_sha=sha(e.wire),eligible_operand_shapes=hx(ceiling),prior_roles={k:len(v) for k,v in g.roles.items() if k in WIDE},dispatch_blocks=len(g.blocks),call_edges=len(g.edges),frame_edges=len(g.frames),sites_kind=g.census,constructor_contacts_before=old_ctr,constructor_contacts_projected=new_ctr,post=post)
    summary.update(inspection=args.inspection,scope_holds=sorted(set(reasons)),authority=False)
    jsonout(e.out/'summary.json',summary);print(json.dumps(summary,sort_keys=True))

if __name__=='__main__':main()
