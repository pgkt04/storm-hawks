"""Cross-compare independent preflight receipts, never accepting them as post evidence."""
import argparse
import json
from pathlib import Path

def compare(link,delta):
    pairs={'roster':(link['approved_sha256'],delta['approved_sha']),'all_projected_files':(link['changed_files'],delta['changed_files']),'all_selected_statements':(link['projected_calls'],{k:v['call'] for k,v in delta['cases'].items()}),'new_kernels':(link['new_operations'],delta['new_kernels']),'old_kernels':(link['operations'],delta['retained_kernels']),'prior_blocks':(link['blocks'],delta['blocks']),'remaining_thread_holds':(link['held_thread_fields'],delta['held_thread_fields']),'active_kinds':(link['kinds'],delta['kinds']),'owner_stop_count':(link['functions_with_stops'],delta['functions_with_stops'])}
    for field,(a,b) in pairs.items():
        if a!=b:raise ValueError('independent projection mismatch: '+field)
    return {'mode':'independent_preflight_comparison','approved':link['approved_sha256'],'matched':list(pairs),'changed_files':len(link['changed_files']),'case_statements':len(link['projected_calls']),'sites_digest':link['changed_files']['sites.tsv'],'link_symbols_digest':link['changed_files']['link_symbols.txt']}

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('link',type=Path);p.add_argument('delta',type=Path);o=p.parse_args();print(json.dumps(compare(*(json.loads(x.read_bytes()) for x in (o.link,o.delta))),indent=2))
