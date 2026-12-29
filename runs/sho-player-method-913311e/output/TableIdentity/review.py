"""Reconcile the RvaNames reverse profile with TableIdentity's independent signed crosswalk.
The peer's source is not imported or executed. All counts below are independently recomputed.
"""
from pathlib import Path
from collections import Counter
import hashlib
import io
import json
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from identity import IMG, PE, bpin, check, getargs, pack, pin, prove, sha


def review(args):
    local=prove(args); root=Path(args.root).resolve(); raw,_=bpin((root/args.baseline).resolve(),args); p=PE(pin(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMG))
    words=local['table_records']; ranges={row[3]:row[8][0] for row in words}; canonical=set(); others=[]
    for row in words:
        for pc in row[7]:
            if p.data(pc+5,7)==bytes.fromhex('64a10000000050'):
                canonical.add((row[3],pc))
            else:
                others.append((row[3],pc))
    source={p+d for t,p in canonical for d in (0,5,11)};roles={}; target={}; start_count=0; tail=0;line_sig=hashlib.sha256()
    relative=local['hypothetical_entire_storage_RVA_numerals_not_pointers']; typed_pc={v[1] for v in relative['typed']}; names={};stamp=Counter();marker_rows={}
    it=io.BytesIO(raw);next(it)
    for line in it:
        a,n,_,o,m,k,t,why=line[:-1].split(b'\t'); a=int(a,16);n=int(n)
        if a in ranges:tail=ranges[a]
        if a<tail:
            check(not o,'owned typed record row');target[a]=(n,m,k);line_sig.update(line);stamp[str((True,k.decode(),why.decode()))]+=1
        if a in source: roles[a]=(n,m);stamp[str((False,k.decode(),why.decode()))]+=1
        if a in typed_pc: names[a]=m.decode()
        if a in (0x694b8e,0x694b9e,0x6958ca,0x687338):marker_rows[hex(a)]=[o.decode(),m.decode(),k.decode(),t.decode(),why.decode()]
        if n==4 and ((m==b'MOV' and p.data(a,4)==bytes.fromhex('8b542408')) or (m==b'PUSH' and p.data(a,16)==bytes.fromhex('ff742410')*4)):start_count+=1
    check(all(tuple(roles[pc+d] for d in (0,5,11))==((5,b'PUSH'),(6,b'MOV'),(1,b'PUSH')) for t,pc in canonical),'typed source triplet geometry')
    check(not source&target.keys() and len(source|target.keys())==70549 and start_count==7427 and len(words)==6870 and len(canonical)==6869 and others==[(0x6955d5,0x69557c)],'peer primary-count crosswalk')
    seq=b''.join(pack(row[3]-p.base) for row in words);check(sha(seq)==local['PE']['table_le32_sha256'],'ordered correspondence'); omitted={row[3] for row in words}-{t for t,pc in canonical};check(omitted=={0x85d80b},'canonical source complement')
    peer_check=None
    if args.peer_json or args.peer_sha:
        check(args.peer_json and args.peer_sha,'partial named peer receipt');peerraw=pin(Path(args.peer_json),args.peer_sha);peer=json.loads(peerraw)
        check(peer['author']=='RvaNames' and peer['pins']['sites']==args.baseline_sha and peer['pins']['index']==args.baseline_index_sha and peer['pins']['selection']==args.approved_sha,'peer comparison lineage')
        raw_into=sorted([[off,va,v,'absolute'] for v,off,va,_ in local['table_raw_contacts']]+[[off,va,v,'relative-shape'] for off,va,v in relative['raw']]);check(raw_into==peer['storage_raw_offset_source_value_domain'],'numerical storage domain raw references')
        fcoord=lambda f:-1 if f=='out' else int(f[2:]); rr=sorted([pc,names[pc],i,op,fcoord(f),space,width,v] for v,pc,i,op,f,space,width in relative['typed'] if space in ('const','ram'));check(not local['table_typed_contacts'] and rr==sorted(peer['storage_typed']),'numerical storage domain typed references')
        roster=[]
        for r in words:
            ix,s,v,t,m,raws,refs,pushes,(end,shape,dsig,descriptor)=r;pcs=[x for x in range(t,end) if x in target];err=[x for x in pcs if target[x][2]==b'stop'];last=pcs[-1]; tag='common' if descriptor else 'other'; check(len(refs)==len(pushes),'not exclusively typed PUSH references');refs2=[[pc,'PUSH',i,op,fcoord(f),space,w] for pc,i,op,f,space,w in refs];marker=descriptor[1] if descriptor else p.word(pcs[5]+1)
            roster.append([ix,s,v,t,tag,marker,last,len(pcs),[a for a in pushes if (t,a) in canonical],raws,refs2,err])
        check(roster==peer['records'] and [r for r in roster if r[1] in {f['slot'] for f in local['focus']}]==peer['focal'],'all record roles, fields, primary and auxiliary sources, stops')
        check(dict(stamp)==peer['sites'] and marker_rows==peer['roles'],'protected ledgers and markers');check(peer['direct_window']==[0x687338,0x43d3e8,p.data(0x687338,5).hex()],'sixth alias bytes'); check(peer['reverse']['tableVA_offset_bytes_sha256']==[local['PE']['table_half_open'][0],local['PE']['file_half_open'][0],len(seq),sha(seq)],'whole table provenance')
        peer_check={'peer_sha256':args.peer_sha,'all_equal_candidate_rows':len(roster),'all_equal_raw_storage_rows':len(raw_into),'all_equal_typed_storage_rows':len(rr),'all_equal_secondary_stop_sites':sum(len(r[-1]) for r in roster),'global_untyped_window_warning':True}
    return {'peer_comparison':peer_check,'reviewed':'RvaNames reverse-label primary result; no approval or execution','baseline':args.baseline_sha,'index':args.baseline_index_sha,'table_le32_sha256':sha(seq),'complete_labels':len(words),'candidate_starts':start_count,'candidate_minus_complete':start_count-len(words),'target_signed_rows':len(target),'target_sites_sha256':line_sig.hexdigest(),'distinct_canonical_installers':len(canonical),'signed_installer_triplet_rows':len(source),'source_target_intersection':len(source&target.keys()),'union':len(source|target.keys()),'outside_canonical_triplet_but_typed':others,'no_listed_source':list(omitted),'focus':[[x['slot'],x['stored_number'],x['resolved_va'],x['installer_rows'][1][0],x['descriptor_va']] for x in local['focus']],'claims_excluded':['loader use of separate eight bytes','reference exclusivity for all table bytes','run permission','post or full-project owner proof']}

if __name__=='__main__':
    try: print(json.dumps(review(getargs(True)),sort_keys=True))
    except (ValueError,OSError,KeyError) as e:sys.exit('HOLD: '+str(e))
