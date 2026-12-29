"""Compare the two authors' inert preflight result files; never import either program."""
import argparse
import hashlib
import json
from pathlib import Path


def compare(ours,peer):
    op=ours['physical']; pp=peer['physical']; pg=peer['graph']
    compared={}
    def same(label,a,b):
        if a!=b:
            raise ValueError(f'{label}: CallerSteps={a!r}, WalkPaths={b!r}')
        compared[label]=a
    same('pre only',ours['mode'],peer['mode']);same('root count',ours['named_statuses']['entry'],pg['roots'])
    same('frontiers SHA-256',ours['frontiers_sha256'],peer['sha256']);same('canonical bytes',ours['frontiers_bytes'],peer['bytes'])
    for key,other in [('graph','metrics'),('path_arcs','arcs'),('unique_path_pcs','unique_path_pcs'),('limit_edges','bounds'),('cut_causes','causes'),('paths_with_repeated_pc','repeated_label_paths')]:
        same(key,ours[key],pg[other])
    for key,other in [('all_case_kinds','kinds'),('program_blocks','spans'),('original_functions','functions'),('active_definitions','operations'),('operation_sites','operation_calls'),('inline_string_sites','special_strings'),('all_cases_without_owner','ownerless'),('all_cases','cases'),('case_kinds','lookup_kinds'),('case_operations','lookup_symbols'),('case_receipt_sha256','receipt')]:
        same(key,op[key],pp[other])
    return compared


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('caller_steps',type=Path);parser.add_argument('walk_paths',type=Path);args=parser.parse_args()
    a=args.caller_steps.read_bytes();b=args.walk_paths.read_bytes();data=compare(json.loads(a),json.loads(b))
    print(json.dumps({'verdict':'OK','caller_steps_receipt_sha256':hashlib.sha256(a).hexdigest(),'walk_paths_receipt_sha256':hashlib.sha256(b).hexdigest(),'agreed':data},sort_keys=True,indent=2))
