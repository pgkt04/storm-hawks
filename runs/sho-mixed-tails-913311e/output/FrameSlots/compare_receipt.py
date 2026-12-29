"""Compare peer *receipts only* to independent sealed physical records. No peer code is imported."""
import argparse
import collections
import json
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from inspect_frames import BASE,W45,MEMBERS,analyze,plans,snapshots
from records import digest,need


def labels(arm):
    return [[ref.value[-1].decode('ascii'),hex(ref.target)] for ref in arm.ref]


def compare(root,receipt):
    peer=receipt.read_bytes(); report=json.loads(peer); raw,tls,_,_=snapshots(root); count=collections.Counter(); changed=set()
    for nm in MEMBERS:changed.update(plans(raw[0][nm]['src'],raw[1][nm]['src'],tls))
    need(report['authority'] is False and report['changed']==list(map(hex,sorted(changed))), 'peer changed roster/authority')
    for i,r in enumerate((BASE,W45)):
        for n in MEMBERS:
            d=raw[i][n]; f,_,widths,info=analyze(d); name=n.decode('ascii'); member=report['members'][r][name]
            fields=dict(start=hex(d['header'].start),end=hex(d['end']),bytes=info['bytes'],text_sha256=d['raw_sha'],text_refs=d['relocs'],
                        unwind=d['unwind'].hex(),frame=f.size,pc=f.pc,client=f.client,result=f.result,spill=f.selector,vector=hex(d['vector']),
                        domain=d['slots'],holes=d['slots']-len(d['src']),default=hex(d['default']),default_labels=labels(d['arms'][None]),
                        reload=info['common_reload'],kinds=dict(collections.Counter(v[2].decode() for v in d['src'].values())))
            need(all(member[k]==v for k,v in fields.items()),f'peer member properties: {r}/{name}');count['member_images']+=1
            arms=member['arms'];need(list(arms)==list(map(hex,d['src'])), 'peer case order or domain')
            for pc,v in d['src'].items():
                a=d['arms'][pc];expected=dict(start=hex(a.start),end=hex(a.start+len(a.blob)),kind=v[2].decode(),exit_width=widths[pc],labels=labels(a),source=v[3].decode(),size=v[0],ops=v[1]);k=hex(pc)
                need(arms[k]==expected,f'peer case fields: {r}/{name}/{k}');count['case_images']+=1;count['case_reference_occurrences']+=len(a.ref);count['terminal_records']+=bool(widths[pc]);
            count['default_reference_occurrences']+=len(d['arms'][None].ref);count['selector_slots']+=d['slots']
    return dict(peer='StackIdentity',check='OK',sha256=digest(peer),changed_cases=len(changed),compared=dict(count))

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',required=True,type=Path);p.add_argument('--receipt',required=True,type=Path);a=p.parse_args();print(json.dumps(compare(a.root.resolve(),a.receipt),indent=2,sort_keys=True))
