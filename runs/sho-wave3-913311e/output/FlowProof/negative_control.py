"""Alter four inventory fields/rows in a bounded scratch copy; verify exact denials."""
import argparse
import csv
import json
from pathlib import Path
import subprocess
import sys


def main():
    p=argparse.ArgumentParser(); p.add_argument('--pe',required=True); p.add_argument('--indexed',required=True); p.add_argument('--flows',type=Path,required=True); p.add_argument('--scratch',type=Path,required=True); a=p.parse_args()
    a.scratch.mkdir(exist_ok=True,parents=True); mutated=a.scratch/'mutated_flows.tsv'
    expected={'0040101d':'mismatch_fallthrough','0040102b':'mismatch_taken','00401035':'mismatch_direct_form','00401056':'mismatch_backing'}
    with a.flows.open(newline='') as src, mutated.open('w',newline='') as dst:
        rdr=csv.DictReader(src,delimiter='\t'); wr=csv.DictWriter(dst,fieldnames=rdr.fieldnames,delimiter='\t'); wr.writeheader()
        for r in rdr:
            va=r['site_va']
            if int(va,16)>=0x405000: break
            if va=='0040101d': r['false_successor']='op:1'
            if va=='0040102b': r['target_va']='00401031'
            if va=='00401035': continue
            if va=='00401056': r['target_backing']='unlisted'
            wr.writerow(r)
    res=a.scratch/'mutated'; cmd=[sys.executable,'-I','-B',str(Path(__file__).with_name('edge_certificate.py')),'--pe',a.pe,'--indexed',a.indexed,'--flows',str(mutated),'--out',str(res)]
    proc=subprocess.run(cmd,capture_output=True,text=True,timeout=30)
    if proc.returncode!=1: raise ValueError(f'unexpected exit {proc.returncode}: {proc.stderr}')
    rep=json.loads(proc.stdout)
    with (res/'sites.tsv').open(newline='') as f:
        observed={r['site_va']:r['class'] for r in csv.DictReader(f,delimiter='\t') if r['class'].startswith('mismatch')}
    with (res/'edges.tsv').open(newline='') as f:
        escaped=[r for r in csv.DictReader(f,delimiter='\t') if r['site_va'] in expected]
    if observed!=expected or escaped or rep['mismatched_sites']!=4 or rep['edge_count']!=4467: raise ValueError((observed,escaped,rep))
    print(json.dumps({'denials':observed,'denied_edges_emitted':len(escaped),'remaining_edges':rep['edge_count']},sort_keys=True))

if __name__=='__main__': main()
