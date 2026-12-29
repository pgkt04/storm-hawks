"""Data-only reciprocal check of independent PlayerOwner artifacts; do not import its implementation."""
import argparse
import csv
import hashlib
import io
import json
from pathlib import Path


def table(path):
    data=path.read_bytes();return list(csv.DictReader(io.StringIO(data.decode('ascii')),delimiter='\t'))

def indexed(rows,cols):
    result={tuple(v[k] for k in cols):v for v in rows};assert len(result)==len(rows),'duplicate key '+str(cols);return result

def compare(left,right,keys,fields,unordered=()):
    a=indexed(left,[c[0] for c in keys]);b=indexed(right,[c[1] for c in keys]);assert a.keys()==b.keys(),('domains differ',keys,set(a)^set(b));
    for k in a:
        for x,y in fields:
            assert a[k][x]==b[k][y],(k,x,y,a[k][x],b[k][y])
        for x,y in unordered:
            assert sorted(a[k][x].split(','))==sorted(b[k][y].split(',')),(k,x,y)
    return len(a)

def go(mine,peer,receipt=None,peer_receipt=None):
    allkeys=[('entry','entry'),('pc','pc')];result={};body=table(mine/'body.tsv');theirs=table(peer/'tiles.tsv');got={(x['entry'],x['pc']) for x in body};
    result['producer_rows']=compare(body,theirs,allkeys,[('bytes','bytes'),('mnemonic','mnemonic'),('ops','ops'),('selector_widths_hex','widths'),('producer_line_sha256','producer_line_sha256'),('old_kind','kind'),('old_reason','reason'),('direct_target','target')],[('local_successors','structural_successors')]);assert (len(got),sum(x['entry']=='0x43d430' for x in body))==(131,48)
    pcs={x['pc'] for x in body};result['case_rows']=compare([x for x in table(mine/'cases.tsv') if x['va'] in pcs],table(peer/'cases.tsv'),[('va','pc')],[('band','file'),('baseline_line','baseline_line'),('baseline_symbol','baseline_scope'),('projected_symbol','if_player_selected')]);
    result['descriptor_roots']=compare(table(mine/'family.tsv'),table(peer/'origins.tsv'),[('root','root')],[('slot','slot'),('target','entry'),('name_va','member_ptr'),('module_va','module_ptr'),('receiver','record'),('cleanup','companion')]);
    result['name_links']=compare(table(mine/'uses.tsv'),table(peer/'uses.tsv'),[('source_line','source_line')],[('entry','extended_target_va'),('export_line','export_line'),('label_physical_line','label_line'),('script','script'),('record_file_offset','record_file_offset'),('scope','qualified_scope'),('candidate_phases','candidate_phases'),('script_line','line'),('load_offset','load_offset'),('member_offset','member_offset'),('call_offset','call_offset'),('origin','origin'),('spelling','spelling')]);
    result['aliases']=compare(table(mine/'collisions.tsv'),table(peer/'aliases.tsv'),[('storage_va','cell')],[('numeric_word','word'),('entry','entry'),('containing_body_site','containing_pc'),('offset_in_site','offset'),('containing_mnemonic','mnemonic')]);
    assert (mine/'proposed.tsv').read_bytes()==(peer/'proposed.tsv').read_bytes();assert (mine/'empty.tsv').read_bytes()==(peer/'empty.tsv').read_bytes();
    if peer_receipt is not None:
        ref=json.loads(receipt.read_bytes());subject=json.loads(peer_receipt.read_bytes());assert ref['approval_rows']==subject['selected'] and not ref['runtime_authorized'] and not subject['runtime_authority'];assert {k:ref[x] for k,x in [('owners','owner_sha256'),('functions','generated_functions_sha256'),('sites','sites_sha256')]}==subject['projected_sha256'];assert ref['registrar_fields']==subject['method_roots']==136
        for e,method in [('0x43d430','player'),('0x44ff10','cancelCallback')]:
            x=ref['methods'][e];y=subject['observed'][method];assert (x['bytes'],x['rows'],x['ops'])==(y['bytes'],y['instructions'],y['ops']);assert {(c['pc'],c['t'],c['published_successor'],c['target_owner']) for c in table(mine/'calls.tsv') if c['entry']==e}==set(map(tuple,y['ordinary']));assert set(y['held'])==(set() if method=='player' else {'0x44fe97','0x44feb1'})
        for side in ('before','after'):
            for k,v in ref['source_links_'+side].items():assert v==subject['labels_'+side][k],('source impact',side,k)
        result['common_forecast']=subject['projected_sha256'];result['peer_report_sha256']=hashlib.sha256(peer_receipt.read_bytes()).hexdigest()
    assert [result[k] for k in ('producer_rows','case_rows','descriptor_roots','name_links','aliases')]==[131,131,136,126,6];return result

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--peer',required=True,type=Path);p.add_argument('--receipt',type=Path);p.add_argument('--peer-receipt',type=Path);a=p.parse_args();assert bool(a.receipt)==bool(a.peer_receipt);print(json.dumps(go(Path(__file__).resolve().parent,a.peer,a.receipt,a.peer_receipt),indent=2))
