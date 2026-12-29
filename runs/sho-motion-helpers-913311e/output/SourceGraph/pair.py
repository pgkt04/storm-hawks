"""Compare independent preflight products; physical/case-only statements are never run."""
import argparse
import csv
import hashlib
import json
import re
from collections import defaultdict
from pathlib import Path

def need(value,tag):
    if not value:
        raise ValueError(tag)

def rows(path):
    with path.open(encoding='ascii',newline='') as f:
        return list(csv.DictReader(f,delimiter='\t'))

def projection(row,keys):
    return tuple(row[k] for k in keys.split())

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root',type=Path,required=True);ap.add_argument('--ours',type=Path,required=True);ap.add_argument('--peer',type=Path,required=True)
    ap.add_argument('--peer-native',action='store_true',help='review SourceTrace native-coordinate outputs against independently counted physical case lines')
    args=ap.parse_args(); ours,peer=args.ours,args.peer
    prefix='post-' if args.peer_native else ''
    physical={}
    if args.peer_native:
        text=(args.root/'runs/sho-motion-helpers-913311e/sources/review.cpp').read_bytes()
        need(hashlib.sha256(text).hexdigest()=='b1f8d0386ee21e665ac8f4f65ade6109173ec12423640d0f06dcddae3004f089','physical source pin')
        for n,s in enumerate(text.splitlines(),1):
            m=re.fullmatch(rb'case (0x[0-9a-f]+):',s)
            if m:
                p=m[1].decode('ascii');need(p not in physical,'ambiguous physical case');physical[p]=str(n)
        need(len(physical)==1440,'native row count')
    def ln(p):return physical.get(p,'')
    a,b=(ours/'origins.tsv').read_bytes(),(peer/(prefix+'origins.tsv')).read_bytes();need(a==b,'canonical origins not byte-identical')
    records=rows(ours/'nested-lines.tsv'); other=rows(peer/(prefix+'records.tsv'))
    expanded={(x['entry'],x['tape'].split('/')[1],x['packet_line'],x['pc'],ln(x['pc'])) for x in records}
    need(len(other)==len(expanded)==1440 and expanded=={projection(x,'entry stage packet_line pc case') for x in other},'nested record mismatch')
    roots=rows(ours/'role-contexts.tsv');byline={x['labels_row']:x for x in roots if x['context']!='no-W43-packet'}
    roles=rows(peer/(prefix+'roles.tsv'));need(len(roles)==len(byline)==95 and {x['labels_line'] for x in roles}==byline.keys(),'role context count')
    cuts=defaultdict(list)
    for x in rows(ours/'stop-contexts.tsv'):
        if x['layer']=='43' and x['reason']=='call-unresolved-entry':cuts[x['entry']].append(int(x['pc'],16))
    same='source line scope name role target witness'
    for x in roles:
        y=byline[x['labels_line']];need(projection(x,same+' entry_case first_stop first_case reason uses')==projection(y,same+' w43_entry_case first_w43_stop first_case first_reason origin_count'),'alias/first-stop mismatch')
        c=cuts.get(x['target']);need(x['first_unresolved']==(hex(min(c)) if c else ''),'first unowned E8 confused with first stop')
    d1,d2={},{}
    for x in rows(ours/'chains.tsv'):
        if args.peer_native:
            for pc_field,case_field in [('w44_primary','w44_primary_case'),('w44_origin','w44_origin_case'),('destination','dest_case'),('first_dest_stop','first_dest_case')]:
                x[case_field]=ln(x[pc_field])
        d = d1 if x['depth']=='1' else d2
        k=(x['labels_row'],x['w43_origin']);need(k not in d,'duplicate contextualized arc');d[k]=x
    paths=rows(peer/(prefix+'paths.tsv'));need(len(paths)==len(d1)==45 and len(d2)==2,'contextual chain counts')
    raw={}
    runs=args.root/'runs'
    for f in [runs/'sho-gap-methods-913311e/trial/packets.jsonl',runs/'sho-motion-helpers-913311e/trial/packets.jsonl']:
        for line in f.read_bytes().splitlines():
            _,(p,sz,m,op),_,h=json.loads(line)
            if m=='CALL':raw[hex(p)]=h
    for x in paths:
        k=(x['labels_line'],x['pc']);y=d1.pop(k)
        need(projection(x,same+' entry_case first_stop first_case reason pc packet_line call_case helper helper_line helper_case')==
             projection(y,same+' w43_entry_case first_w43_stop first_w43_case first_w43_reason w43_origin w42_origin_packet_line w43_origin_case destination dest_packet_line dest_case') and x['stage']==y['dest_tape'].split('/')[1] and raw[x['pc']]==x['bytes'],'first-hop coordinates or literal bytes differ')
        if args.peer_native:
            need(projection(x,'helper_first_stop helper_first_case helper_reason')==projection(y,'first_dest_stop first_dest_case first_dest_reason'),'W44 primary lexical stop differs')
        if x['next_pc']:
            z=d2.pop(k)
            if args.peer_native:
                need(projection(x,'next_helper_first_stop next_helper_first_case next_helper_reason')==projection(z,'first_dest_stop first_dest_case first_dest_reason'),'W44 secondary lexical stop differs')
            need(projection(x,'next_pc next_call_case next_packet_line next_helper next_helper_line next_helper_case')==projection(z,'w44_origin w44_origin_case w44_origin_trial_line destination dest_packet_line dest_case') and x['next_stage']==z['dest_tape'].split('/')[1] and raw[x['next_pc']]==x['next_bytes'],'second-hop coordinates differ')
        else:
            need(k not in d2 and not any(v for k,v in x.items() if k.startswith('next_')),'missing or inferred continuation')
    need(not (d1 or d2),'unconsumed origins')
    early=sum(x['first_unresolved']!='' and int(x['first_unresolved'],16)>int(x['first_stop'],16) for x in roles)
    print(json.dumps(dict(peer='SourceTrace',result='OK',origin_sha256=hashlib.sha256(a).hexdigest(),origin_rows=46,role_contexts=len(roles),nested_records=len(expanded),joined_record_occurrences=len(records),first_hops=45,nested_contexts=2,earlier_lexical_stops=early,missing_W43=sum(x['context']=='no-W43-packet' for x in roots),mode='peer-native-evidence' if args.peer_native else 'preflight'),sort_keys=True))

if __name__=='__main__': main()
