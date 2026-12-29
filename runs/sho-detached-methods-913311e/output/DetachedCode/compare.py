"""Compare two independent W43 receipts. Both verifiers must first bind to the sealed bundle."""
import argparse
import hashlib
import json
import re
from pathlib import Path


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('own',type=Path); p.add_argument('peer',type=Path); p.add_argument('--root',type=Path,default=Path('.'));args=p.parse_args()
    own=args.own.read_bytes(); peer=args.peer.read_bytes(); a=json.loads(own); b=json.loads(peer)
    def same(tag,x,y):
        if x!=y: raise ValueError('mismatch: '+tag)
        comparisons.append(tag)
    comparisons=[]
    for k,j in [('baseline_index_sha256','index'),('baseline_catalog_sha256','catalog'),('baseline_sites_sha256','sites'),('roster_sha256','roster'),('packets_sha256','trial'),('inspection_entries','entries'),('rows','rows'),('ops','ops'),('bytes','bytes')]: same(j,a[k],b[j])
    for k,j in [('active_edges','edges'),('active_blocks','blocks'),('storage_rules','storage_rules'),('cmake_listed_cpp','sources'),('sealed_outputs','sealed_generated_files'),('service_bindings','services.tsv'),('switches','switches.tsv')]:same('W42 '+j,a['active'][k],b['baseline'][j])
    same('W42 incoming records',[x.split('\t') for x in a['active']['existing_contacts_tsv']],b['baseline']['held_contacts'])
    for k,j in [('kinds','kinds'),('stop_reasons','stops'),('call_stop_reasons','call_holds'),('outside_scope_orphan_branches','zero_owner_branch_targets_outside_view')]:same(j,a['post'][k],b[j])
    for k,j in [('bands','bands'),('blocks','blocks'),('distinct_kernels','kernels')]:same('view '+j,a['post'][k],b['post'][j])
    same('all 3,318 case/ledger/location records and four output pins',a['post_digests'],b['post']['files'])
    same('full 97-block partition',a['block_starts'],b['post']['block_starts'])
    same('240 kernel identities / 2800 invocations',[a['post']['W42_exact_kernel_bodies'],a['post']['ordinary_step_kernel_call_sites']],[b['post']['exact_W42'],b['post']['kernel_sites']])
    new=a['post']['new_kernel_instances_of_W42_family']; peer_new=b['post']['new']; same('six novel IDs',sorted(new),sorted(peer_new))
    def pin(path,seal):
        raw=path.read_bytes()
        if hashlib.sha256(raw).hexdigest()!=seal:raise ValueError('changed '+str(path))
        return raw
    code=pin(args.root/'runs/sho-detached-methods-913311e/sources/review.cpp',a['post_digests']['review.cpp']); packets=pin(args.root/'runs/sho-gap-methods-913311e/trial/packets.jsonl',a['packets_sha256'])
    pc_evidence={}; body_evidence={}
    for line in packets.splitlines():
        _,row,w,_=json.loads(line); pc_evidence[hex(row[0])]=(w,hashlib.sha256(line).hexdigest())
    for m in re.finditer(rb'^(?:void|bool) (op_\w+)\([^\n]*\) \{\n.*?^\}\n',code,re.M|re.S):
        name=m[1].decode('ascii')
        if name in new:body_evidence[name]=hashlib.sha256(m[0]).hexdigest()
    for name,proof in new.items():
        peer_rows=peer_new[name]; same(name+' sites',proof['sites'],[r['pc'] for r in peer_rows])
        for r in peer_rows:
            same(name+' body/packet/selector',(body_evidence[name],*pc_evidence[r['pc']]),(r['body_sha256'],r['widths'],r['packet_sha256']))
    same('authority',[False,False],[b['linked'],b['runtime_authority']])
    print(json.dumps({'independent_receipts_agree':comparisons,'own_sha256':hashlib.sha256(own).hexdigest(),'peer_sha256':hashlib.sha256(peer).hexdigest()},indent=2))


if __name__=='__main__': main()
