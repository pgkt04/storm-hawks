"""Cross-review two signed negative receipts. Treat the union of every loose origin
and every possibly newly reached label as a byte region for literal contact checks.
This is not an activation set or an alternate entry policy. Data only; no IR runs.
"""
import argparse
from collections import Counter
import io
import json
from pathlib import Path
import re
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from check import IMAGE,S36,S37,ck,pin,addrs,sealed_set,word


def review(a):
    ours=json.loads(pin(a.paths,a.paths_sha));peer=json.loads(pin(a.peer,a.peer_sha));sig=ours['sites']
    ck(sig in (S36,S37) and sig==peer['baseline'] and ours['approved']==peer['approval_sha'] and ours['projected']==peer['projected'],'different signed projection')
    selected=set(ours['selected']);ck(selected==set(peer['selected']) and len(selected)==4,'requires complete proposed cut')
    ck(ours['returns_before']==peer['cuts']['before_returns'] and ours['returns_after']==peer['cuts']['after_returns'],'return relation mismatch')
    ck(set(ours['catalogue'])==set(peer['candidates']) and len(ours['catalogue'])==84,'candidate set mismatch')
    local=0
    for pc,item in ours['catalogue'].items():
        second=peer['candidates'][pc]
        ck((not item['hold'])==(second['role']=='probe'),'role verdict '+pc)
        if 'owner' in item:
            ck(item['owner']==second['owner'] and set(item['first_terminal'])=={v.split(':')[0] for v in second['terminals']},'first-terminal set '+pc);local+=1
        else:ck(second['role']=='unowned','orphan')
    for mode,alternate in (('matched','matched'),('conservative','liberal')):
        ours_m=ours['models'][mode];theirs=peer['cuts'][alternate];baseline=ours_m['preimage_before'];delta=ours_m['all_start_delta']
        ck(baseline=={'count':theirs['nodes'],'sha256':theirs['sha256']}==delta['changed_origins'],'origin relation '+mode)
        ck(ours_m['roles_before']['entry']==theirs['entries'] and {k:r['starts']['count'] for k,r in delta['per_producer'].items()}==theirs['individual'],'origin entries or per-site counts '+mode)
    delta=ours['models']['conservative']['all_start_delta']
    labels={int(v,16) for grp in delta['groups'] for v in grp['origins']}|{int(v,16) for v in delta['all_destinations']}
    ck(len(labels)==831,'loose origin/continuation union')
    base=a.root/'runs'/('sho-sync-roots-913311e' if sig==S36 else 'sho-thread-values-913311e')/'generated'
    raw=pin(base/'sites.tsv',sig);starts={hex(v).encode() for v in labels};region=set(); rows=0
    for line in io.BytesIO(raw):
        addr,_,tail=line.partition(b'\t')
        if addr in starts:
            n=int(tail.partition(b'\t')[0]);p=int(addr,16);region.update(range(p,p+n));rows+=1
    ck(rows==len(labels) and len(region)==2798,'listed extent census')
    targeted={hex(v).encode() for v in region};edges=[];returns=[]
    f=io.BytesIO(raw);next(f)
    for line in f:
        addr,n,_,owner,m,kind,t,_=line[:-1].split(b'\t')
        if t in targeted:
            edges.append((int(addr,16),int(t,16),'CALL' if m==b'CALL' else 'BRANCH' if m==b'JMP' else 'CBRANCH' if kind==b'branch' else m.decode()))
        if m==b'CALL':
            pc=int(addr,16);resume=pc+int(n)
            if resume in region:returns.append((pc,resume))
    ck(all(t in labels for _,t,_ in edges) and all(t in labels for _,t in returns),'interior graph reference')
    image=pin(a.root/'Storm Hawks Sky Race/dev/game/sho.exe',IMAGE);pe=word(image,60);baseva=word(image,pe+52);sections=[(0,word(image,pe+84),baseva)]
    n=struct.unpack_from('<H',image,pe+6)[0];first=pe+24+struct.unpack_from('<H',image,pe+20)[0]
    for s in range(first,first+40*n,40):
        rva,size,off=struct.unpack_from('<III',image,s+12);sections.append((off,off+size,baseva+rva))
    words=[]
    for match in re.compile(rb'(?=..[\x40-\x89]\0)',re.S).finditer(image):
        off=match.start();dest=word(image,off)
        if dest not in region:continue
        source=next(va+off-lo for lo,hi,va in sections if lo<=off<hi)
        words.append([hex(source),hex(dest),'label' if dest in labels else 'interior'])
    counts=Counter(c for _,_,c in edges)
    ck(counts=={'CALL':48,'CBRANCH':54,'BRANCH':8} and len(returns)==89 and len(words)==10 and sum(x[2]=='label' for x in words)==3,'independent edge/word census differs')
    return {'baseline':sig,'scope_sha256':a.peer_sha,'paths_sha256':a.paths_sha,'candidate_verdicts':len(ours['catalogue']),
            'same_owned_first_terminal_sets':local,'both_origin_digests_agree':True,'enlarged_starts':sealed_set(labels),
            'enlarged_bytes':sealed_set(region),'site_direct_references':dict(counts),'own_call_resume_literals_by_ledger':len(returns),
            'code_and_data_word_contacts':words,'interior_site_targets_or_resumes':0,'authority':'none'}

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    for key in ('root','paths','peer'):parser.add_argument('--'+key,type=Path,required=True)
    for key in ('paths-sha','peer-sha'):parser.add_argument('--'+key,required=True)
    print(json.dumps(review(parser.parse_args()),sort_keys=True))
