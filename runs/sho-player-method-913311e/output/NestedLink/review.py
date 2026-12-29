"""Independent W38 source-delta crosswalk from the linked receipt, hashing only. No files generated."""
import hashlib,json,sys,re
from pathlib import Path
H=hashlib.sha256
ROOT=Path.cwd();HERE=Path(__file__).resolve().parent
primary=sys.argv[1:]==['--primary'];w40=primary or sys.argv[1:]==['--w40'];peers=HERE.parent/'DynamicOwner'; base=ROOT/('runs/sho-backward-methods-913311e/generated' if w40 else 'runs/sho-string-sentinels-913311e/generated')
def load(p):return json.loads(p.read_bytes())
def need(x,s):
    if not x:raise ValueError(s)
def digest(p):return H(p.read_bytes()).hexdigest()
catp=base/'generated.json';need(digest(catp)==('096d298668de0944f70db195a4cac88372b27d1c7bae4914fd059645b38e3b66' if w40 else '6e0b47dde902b155f39f14c3f5841e185eccb7601e9f9b8733a68137aee45f64'),'baseline catalog');cat=load(catp)['files'];summary={}
for name in ('empty','forecast'):
    rec=('w40-'+('one' if name=='forecast' else 'empty') if w40 else name)+'.json';peerp=peers/(rec.replace('w40-','primary-') if primary else rec);lp=HERE/(('primary.json' if name=='forecast' else 'identity.json') if primary else rec);peer,x=load(peerp),load(lp);want=x['new_outgoing'];added={int(pc,16):(t,r) for pc,t,r,*_ in want};yes=bool(want);loc=x['all_incoming_explicit_branch'];expected={}
    need(peer['projected_owners']==x['projected_owners_sha'] and peer['projected_sites']==x['projected_sites_sha'] and peer['blocks']==x['projected_blocks'] and peer['edges']==x['projected_edges'] and not peer['authority'],'wrong primary hash or geometry');need(peer['inserted_triples']==[v[:3] for v in want] and peer['inbound_targets']==dict(loc),'wrong directed records')
    if yes:
        expected['sites.tsv']=x['projected_sites_sha'];ns='orphan_0043d3b0';part='part_0043d3b0';fn='fn_0043d430';cases=x['player_arm_templates'];need(len(cases)==48 and len(loc)==6,'physical arm domain')
        for f in ('program.cpp','link_symbols.txt','functions.tsv','bands/00430000.cpp'):
            path=base/f;need(digest(path)==cat[f],'old content');h=H();inside=False;cur=None;pending=list(want);done=False
            def emit(s):h.update(s.encode('ascii'))
            with path.open('r',encoding='ascii',newline='') as rd:
                for l in rd:
                    if f=='program.cpp':
                        if ns in l:
                            if l.startswith('Transfer '):emit(l.replace(ns,part)+l.replace(ns,fn))
                            else:emit('{0x43d3b0,0x43d430,0x43d430,&'+part+'},\n{0x43d430,0x43d439,0x43d430,&'+fn+'},\n')
                            continue
                        if 'std::array<CallEdge,' in l:inside=True;l=l.replace(str(x['baseline']['edges']),str(x['projected_edges']))
                        elif inside and l.startswith('{0x'):
                            pc=int(l[1:l.index(',')],16)
                            while pending and int(pending[0][0],16)<pc:emit('{'+','.join(pending.pop(0)[:3])+'},\n')
                        elif inside and l=='}};\n':need(not pending,'missing ordered edge');inside=False
                    elif f=='link_symbols.txt' and l==ns+'\n':l=part+'\n'+fn+'\n'
                    elif f=='functions.tsv' and not done and re.match(r'^[0-9a-f]{8}\t',l) and int(l[:8],16)>0x43d430:
                        emit('0043d430\tFUN_0043d430\t0\tDEFAULT\t137\t0043d3b0-0043d438\t48\t206\t0\n');done=True
                    elif f.startswith('bands/'):
                        if l.startswith('Transfer '):
                            inside=ns+'(' in l
                            if inside:emit('// FUN_0043d430 (entry 0x43d430)\n');l=l.replace(ns,part)
                        if inside:
                            if l.startswith('case '):
                                cur=l[5:-2]
                                if cur=='0x43d430':emit('default: return stop(pc,"dispatch","unaligned instruction");\n}\n}\n// FUN_0043d430 (entry 0x43d430)\nTransfer '+fn+'([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n')
                            if cur and int(cur,16) in added:
                                if l.startswith('// guest '):l=l.replace('kind=stop','kind=call')
                                elif l.startswith('return stop('):t,r=added[int(cur,16)];l=f'return call(m,0x43d430,{cur},{t},{r});\n'
                            if cur in dict(loc) and l.startswith('return branch('):l=l.replace('branch(0x0,','branch(0x43d430,',1)
                    emit(l)
            expected[f]=h.hexdigest()
        stats=load(base/'program.json');need(digest(base/'program.json')==cat['program.json'],'W38 stats');stats['functions']+=1;stats['blocks']=x['projected_blocks'];stats['orphan_instructions']-=len(cases);stats['kinds']['call']=x['projected_roles']['call'];stats['kinds']['stop']=x['projected_roles']['stop'];stats['stops']['call-unowned-resume']-=len(want);expected['program.json']=H((json.dumps(stats,indent=2)+'\n').encode()).hexdigest()
    need(peer['changed_outputs']==expected and peer['unchanged_outputs']==len(cat)-len(expected),'unexpected output hashes');summary[name]={'peer_receipt':digest(peerp),'physical_receipt':digest(lp),'checked_output_deltas':expected,'owners':peer['projected_owners'],'site_rows':peer['changed_sites'],'blocks':peer['blocks'],'edges':peer['edges'],'frame_digest':peer['frames_sha256']}
    if primary:
        band='bands/00430000.cpp';text=(base/band).read_bytes();need(H(text).hexdigest()==cat[band],'unchecked band input');chunk=text.split(b'Transfer orphan_0043d3b0([[maybe_unused]] Client& m,u32 pc) {\nswitch(pc) {\n',1)[1].split(b'default: return stop(pc',1)[0].splitlines(keepends=True);need(len(chunk)==144,'not precisely 48 cases');arm={pc:op for pc,_,op in x['baseline']['arms']};computed=[]
        allcalls={int(v,16):(t,r) for v,t,r,*_ in load(HERE/'primary.json')['new_outgoing']} if not yes else added;targets=dict(loc)
        for j in range(0,len(chunk),3):
            line,comment,sem=chunk[j:j+3];pc=line[5:-2].decode();va=int(pc,16);raw=line+comment+sem;z=re.fullmatch(rb'// guest (0x[0-9a-f]+) size=([0-9]+) ops=([0-9]+) kind=(\w+)\n',comment);need(z and z[1].decode()==pc,'case literal');kind=z[4].decode();after=raw;t=allcalls[va][0] if va in allcalls else targets.get(pc);newkind=kind
            if yes and kind=='stop':
                t,r=added[va];after=line+comment.replace(b'kind=stop',b'kind=call')+f'return call(m,0x43d430,{pc},{t},{r});\n'.encode();newkind='call'
            elif yes and kind=='branch':after=line+comment+sem.replace(b'branch(0x0,',b'branch(0x43d430,')
            if kind in ('native','branch'):need(arm[pc].split(',')[0].encode()+b'(m,' in sem,'physical-vs-source operation')
            else:need(arm[pc]==kind,'physical-vs-source terminal')
            computed.append({'pc':pc,'size':int(z[2]),'ops':int(z[3]),'target':t,'pre_kind':kind,'expected_kind':newkind,'expected_symbol':('part_0043d3b0' if va<0x43d430 else 'fn_0043d430') if yes else 'orphan_0043d3b0','before_case_sha256':H(raw).hexdigest(),'expected_case_sha256':H(after).hexdigest()})
        need(computed==peer['source_cases'] and peer['held_not_near_direct_stops']==['0x44fe97','0x44feb1'],'case digest or held control mismatch');ours={q['cell']:q for q in x['original_observations']['six_retained_cells']};need(len(ours)==len(peer['preserved_raw_observations'])==6,'missing observation');
        for y in peer['preserved_raw_observations']:
            v=ours.pop(y['cell']);need(v['file_offset']==y['file_offset'] and (v.get('bytes') or v.get('original_five_bytes'))==y['original_bytes'] and (v.get('stored_numeric') or v.get('overlapping_le32'))==y['raw_word'] and v.get('resolved_va_distinct')==y.get('separate_resolved_va') and v.get('stopped_site')==y.get('retained_unowned_stop') and v.get('listed_ordinary_triple')==y.get('unchanged_ordinary_triple'),'original contact semantics differ')
        summary[name]['case_digest_fields_checked']=len(computed);summary[name]['source_case_hash_changes']=sum(v['before_case_sha256']!=v['expected_case_sha256'] for v in computed);summary[name]['raw_observations_checked']=6
print(json.dumps(summary,sort_keys=True,indent=2))
