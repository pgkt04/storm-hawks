"""Compare independent direct evidence artifacts; never import or run another verifier."""
import argparse
from collections import Counter
import struct
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from ingress import BASES, INDEX, IMAGE, PACK, SEEDS, sha, pinned, need, tab


def compare(root,d,peer):
    me=json.loads((d/'counts.json').read_bytes());other=json.loads((peer/'summary.json').read_bytes());w=root/'runs/sho-player-method-913311e';tr=root/'runs/sho-gap-methods-913311e';s,c,i,o=BASES[w.name]
    need(me['baseline']==s and me['index']==i and other['baseline']=='W41','W41 required')
    own={'contacts.tsv':me['evidence_sha'],'numeric-rva.tsv':me['numeric_rva_sha'],'proposed.tsv':me['proposed'],'dispositions.tsv':me['dispositions_sha'],'held.tsv':me['held_sha']};right={k:pinned(peer/k,v) for k,v in other['outputs'].items()};left={k:pinned(d/k,v) for k,v in own.items()}
    rr=lambda k:list(tab(right[k]));cs=list(tab(left['contacts.tsv']));qs=tab(left['numeric-rva.tsv']);counts={}
    def same(name,first,second):
        a,b=Counter(first),Counter(second)
        if a!=b:raise ValueError(name+': ours only '+repr(list((a-b).items())[:2])+'; peer only '+repr(list((b-a).items())[:2]))
        counts[name]=sum(a.values())
    need(left['proposed.tsv']==right['proposed.tsv'],'unequal exact roster');same('held_entries',(r['entry'] for r in tab(left['held.tsv'])),(r['entry'] for r in rr('held.tsv')))
    for a,b in [('absolute_windows','raw_offsets'),('candidate_body_bytes','body_bytes'),('source_entries','entries'),('installer_owners','installer_owners')]:need(me[a]==other[b],a)
    need(me['eh']['exception_handlers']==other['handlers'] and me['eh']['fs_installers']==other['installers'],'PE role census')
    pefields=[];ps=[];cmap={v:k for k,row in [(r['entry'],r) for r in tab(pinned(tr/'seeds.tsv',SEEDS))] for v in row['cells'].split(',')};role={}
    for row in tab(pinned(root/'runs/sho-source-labels-913311e/labels.tsv',me['label'])):
        v=hex(int(row['witness'],16)+(4 if row['role']=='method' and row['source']=='members' else 0))
        if cmap.get(v)==row['target']:role[v]=row['role']
    for row in cs:
        e,k,x,y,ver,tag=row.values();form='va' if k=='absolute-word' else 'cell' if k=='registration-metadata-word' else ''
        if not form:continue
        prefix,offset=tag.split('@file:');off,*rest=offset.split(';');sec=prefix.split(';')[-1];label=prefix.split(';')[0]
        if form=='va':label='registration-'+role[x] if ver=='allowed' else 'unresolved-va' if not rest else 'also-rva-field:'+rest[0].split(':')[-1]
        pefields.append((e,off,sec,x,form,y,label))
    for q in qs:pefields.append((q['entry'],q['file_offset'],q['section'],q['source'],'numeric-rva',q['plus_base'],q['field']))
    norm={'primary':'getter-primary','single':'getter-primary','paired':'getter-secondary','mapping-table-parent':'protocol-table-parent','metadata-unresolved':'unbound'}
    for r in rr('words.tsv'):ps.append(tuple(r[k] for k in ('entry','offset','section','source','form','value_or_resolved'))+(norm.get(r['disposition'],r['disposition']),))
    same('file_windows',pefields,ps)
    rel=[];cpy=[];rm={'matched-local-control':'internal-control','embedded-old-owned':'owned-interior','embedded-old-unowned':'old-untrusted','prior-listed-start':'old-start','foreign-packet-carrier':'foreign-trial','embedded-own-packet':'self-interior','unlisted-source':'gap-unknown','unresolved-own-boundary':'outside-packet'}
    for r in cs:
        if r['class']!='relative-window':continue
        name,*carrier,raw=r['details'].split(';');raw=bytes.fromhex(raw.split('=')[1]);
        if carrier==['-']:pc=ow=''
        else:pc,n,ow=carrier
        rel.append((r['entry'],r['source'],str(len(raw)),r['value'],pc,ow,rm[name]))
    for r in rr('relative.tsv'):
        name=r['disposition'];name='outside-packet' if name in ('unmatched-start','outside-packet','outside-packet-target','untransported-target') else name
        cpy.append(tuple(r[k] for k in ('entry','source','bytes','target','carrier','owner'))+(name,))
    same('relative_windows',rel,cpy)
    new=[];prior=[];old_data={};calls={};branch={};install=set();notentry=set();thunks=set();ordinary=set()
    for r in cs:
        e,k,src,v,res,txt=r.values();info=txt.split(';');attrs=dict(x.split('=',1) for x in info if '=' in x and x.startswith(('src=','ord=','tail=')));key=(e,src,v)
        if k=='typed-registration-metadata':
            op,j,space,width=info[1].split(':');old_data[(src,v)]=(e,op,j,attrs['ord'],space,width);continue
        if k=='typed-body':
            op,j,space,width=info[1].split(':');freq=attrs['ord']
            if attrs['src']=='prior':prior.append((src,v,e,op,j,freq,space,width));continue
            disp={'self-fip':'self-fip','local-control':'internal-control','own-call-continuation-field':'resume-'+attrs.get('tail',''),'other-contact':'outside-packet'}[info[0]]
            new.append((attrs['src'],src,e,v,op,freq,j,disp));continue
        if k=='nonentry-call':notentry.add(key)
        if k=='thunk-call':thunks.add(key)
        if k in ('other-installer-owner-contact','callee-installer-owner'):install.add(key)
        if k=='prior-nonthunk-call-field':ordinary.add(key)
        if k=='external-branch':branch[key]=txt
        if k=='indirect-transfer':calls[(e,src,txt,'')]='denied-indirect'
    same('trial_typed_fields',new,(tuple(r[k] for k in ('entry','pc','target_entry','target','op','ordinal','slot','disposition')) for r in rr('typed.tsv')))
    same('self_fip_precedents',((r['source'],r['details'].split('old-self-template=')[1]) for r in cs if 'old-self-template=' in r['details']),((r['pc'],r['prior_template']) for r in rr('typed.tsv') if r['disposition']=='self-fip'))
    prior_peer=[];metadata_peer=[];tags=[];sites={};interested={r['pc'] for r in rr('old.tsv')}
    with (w/'generated/sites.tsv').open('rb') as f:
        import hashlib
        hh=hashlib.sha256();hh.update(next(f));wanted={x.encode() for x in interested}
        for l in f:
            hh.update(l);pc=l.split(b'\t',1)[0]
            if pc in wanted:
                fields=l.rstrip(b'\n').decode('ascii').split('\t');sites[fields[0]]=fields
        need(hh.hexdigest()==s,'sites digest')
    for r in rr('old.tsv'):
        pc,owner,m,kind,detail,tag,dest,t=r.values();fields=sites[pc];need((owner,m,kind)==(fields[3] or '0x0',fields[4],fields[5]),'old site identity')
        if tag.startswith('typed-'):
            op,freq,j,space,width=detail.split('/');e=cmap[t] if tag=='typed-metadata' else t
            (metadata_peer if tag=='typed-metadata' else prior_peer).append((pc,dest,e,op,j,freq,space,width))
        else:tags.append((pc,dest,t,tag))
    same('prior_typed_body',prior,prior_peer);same('prior_typed_metadata',((pc,v,*data) for (pc,v),data in old_data.items()),metadata_peer)
    same('prior_structural_fields',((r['source'],r['value'],r['entry'],'site' if r['class']=='old-site-target' else 'adjacent') for r in cs if r['class'] in ('old-site-target','old-boundary')),tags)
    owners={hex(int(r['entry_va'],16)):r['thunk']=='1' for r in tab(pinned(w/'export/functions.tsv',o))}
    for e,pc,v in ordinary|notentry|thunks:
        key=e,pc,v;calls[e,pc,'CALL',v]='installer-owning-target' if key in install else 'not-prior-entry' if key in notentry else 'thunk' if key in thunks else 'ordinary-entry-shape'
    for (e,pc,v),op in branch.items():calls[e,pc,op,v]='installer-owning-target' if (e,pc,v) in install else 'not-prior-entry' if v not in owners else 'thunk' if owners[v] else 'ordinary-entry-shape'
    same('outgoing_transfers',((*k,v) for k,v in calls.items()),(tuple(r.values()) for r in rr('calls.tsv')))
    # Compare all mapped operand coordinates. Virtual-only tails are address observations,
    # not file extents: they cannot supply literal words or initialized bytes.
    pe=pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE);peoff=struct.unpack_from('<I',pe,60)[0];opth=peoff+24;sh=opth+struct.unpack_from('<H',pe,peoff+20)[0];sections=[]
    for j in range(struct.unpack_from('<H',pe,peoff+6)[0]):
        name,vs,rva,raw,_=struct.unpack_from('<8sIIII',pe,sh+40*j);start=struct.unpack_from('<I',pe,opth+28)[0]+rva;sections.append((start,start+min(vs,raw),start+vs,name.rstrip(b'\x00').decode('ascii')))
    bodies=json.loads(pinned(tr/'trial/index.json',INDEX))['bodies'];bodybytes={v for bd in bodies.values() for l,h in bd['ranges'] for v in range(l,h)};data=[];tail=[];oldbacked=[]
    for line in pinned(tr/'trial/packets.jsonl',PACK).splitlines():
        e,(pc,size,m,ops),_,_=json.loads(line)
        for op,out,ins in ops:
            for j,node in enumerate([out,*ins],-1):
                if not node or node[0] not in ('ram','const'):continue
                tag,val,width=node
                if val in bodybytes or (j==0 and tag=='ram' and op in ('CALL','BRANCH','CBRANCH')):continue
                for lo,back,end,area in sections:
                    if lo<=val<end:
                        tup=(hex(e),hex(pc),hex(val),area,op,str(j),tag,str(width));data.append(tup)
                        if val>=back:tail.append(tup)
                        elif area!='.text':oldbacked.append(tup)
                        break
    mapped=[]
    for row in cs:
        if row['class']=='mapped-nontext-operand':
            area,shape=row['details'].split(';');mapped.append((row['entry'],row['source'],row['value'],area,*shape.split(':')))
    same('file_backed_nontext_operands',mapped,oldbacked);same('all_mapped_operands',data,(tuple(z.values()) for z in rr('operands.tsv')));counts['virtual_only_data_operands']=len(tail)
    counts['virtual_only_distinct_values']=len({z[2] for z in tail});counts['virtual_only_owners']=len({z[0] for z in tail});need(all(z[3]=='.data' for z in tail),'unexpected virtual section')
    return {'baseline':s,'peer_summary':sha((peer/'summary.json').read_bytes()),'peer_source':sha((peer/'sweep.py').read_bytes()),'ours':me['evidence_sha'],'proposed':me['proposed'],'counts':counts}

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--root',required=True,type=Path);p.add_argument('--peer',required=True,type=Path);a=p.parse_args()
    try:print(json.dumps(compare(a.root,Path(__file__).resolve().parent,a.peer),sort_keys=True))
    except (OSError,ValueError,KeyError) as e:print('REFUSED:',e,file=sys.stderr);sys.exit(2)
