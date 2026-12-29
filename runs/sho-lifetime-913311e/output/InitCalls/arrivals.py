"""Additional raw-reference/implied-resume check for the exact generated windows.
Reads approved, pinned metadata only; raw matches or lack of them are not grants.
Usage: python -I -B arrivals.py REPOSITORY > arrivals.json
"""
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import sys

# Only this audit's own trusted module, never application/repository code.
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
from review import INT, PINS, Index, Owners, PE, check_call, need, rows, sha


def inspect(repo):
    files={k:repo/p for k,(p,_) in PINS.items()}
    for key in ('image','sites','ir','index','owners','bands','widths'):
        with files[key].open('rb') as f:
            need(hashlib.file_digest(f,'sha256').hexdigest()==PINS[key][1], 'changed source: '+key)
    local=HERE/'sites.tsv'
    need(sha(local.read_bytes())=='c4c7d62c11b6ff71d05b2967cc7cc3ecf54cef89c3847d4771f128ec85bafdea','changed window manifest')
    roots=list(rows(local));pe=PE(files['image'].read_bytes());owners=Owners(files['owners'])
    protected={v:INT(r['pc']) for r in roots for v in range(INT(r['push'])+1,INT(r['cleanup'])+3)}
    hits=[]; overlap=defaultdict(list)
    for target,pc in protected.items():
        word=target.to_bytes(4,'little');offset=0
        while (offset:=pe.data.find(word,offset))!=-1:
            section=next((s for s in pe.sections if s[4]<=offset and offset+4<=s[4]+min(s[2],s[3])),None)
            va=section[1]+offset-section[4] if section else None
            item=dict(caller=hex(pc),referenced_byte=hex(target),raw_file_offset=hex(offset),section=section[0].decode() if section else '',va=hex(va) if va else '',overlapping_rows=[])
            if va:
                for pos in range(va-14,va+4): overlap[pos].append((va,item))
            hits.append(item);offset+=1
    resumes=[]; selected={}
    for s in rows(files['sites']):
        a=INT(s['va']);n=int(s['size'])
        if s['mnemonic']=='CALL' and a+n in protected:
            resumes.append(dict(caller=hex(protected[a+n]),source=hex(a),return_word=hex(a+n),target=s['target'],kind=s['kind'],reason=s['reason']))
            selected[a]=s
        for va,item in overlap.get(a,()):
            if a+n>va:
                selected[a]=s;item['overlapping_rows'].append(hex(a))
    ir=Index(files).take(set(selected));evidence={}
    for r in resumes:
        a=INT(r['source']); need(a==INT(r['caller']),f'additional listed call returning into window at {a:#x}')
        check_call(a,INT(r['target']),*ir[a])
    for hit in hits:
        for k in hit['overlapping_rows']:
            a=INT(k);record,widths=ir[a];s=selected[a];o=owners.at(a,record[1])
            need((record[1],record[2],len(record[3]),hex(o) if o else '')==(int(s['size']),s['mnemonic'],int(s['ops']),s['owner']), 'overlap join')
            evidence[k]=dict(owner=s['owner'],kind=s['kind'],bytes=pe.get(a,record[1]).hex(),ir=record,selector_widths=list(widths))
    return dict(scope='Raw address literals and ALL W16-listed CALL fallthroughs strictly after size PUSH start through ADD ESP,4 inclusive. No indirect, callback or provenance grant.',protected_bytes=len(protected),literal_file_matches=hits,overlapping_evidence=evidence,listed_implied_call_resumes=resumes)

if __name__=='__main__':
    print(json.dumps(inspect(Path(sys.argv[1])),indent=2))
